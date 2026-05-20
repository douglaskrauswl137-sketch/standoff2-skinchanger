 #include <windows.h>
#include "SkinChangerBackend.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <thread>
 #include <shlobj.h>
#include <cwctype>
#include <unordered_map>
#include "EmbeddedSignatures.h"

static const std::unordered_map<std::wstring, std::vector<unsigned char>>& embeddedSignatures = GetEmbeddedSignatures();

SkinChangerBackend::SkinChangerBackend()
    : autoInject_(true), autoRestore_(true)
{
    mem_.hProcess = nullptr;
    mem_.processId = 0;

    initializeDefaultSkins();
    loadSignatures();
    
    for (const auto& categoryPair : categorizedSkins_) {
        for (const auto& skin : categoryPair.second) {
            auto it = std::find_if(availableSkins_.begin(), availableSkins_.end(),
                [&](const Skin& s) { return s.id == skin.id; });
            if (it == availableSkins_.end()) {
                availableSkins_.push_back(skin);
            }
        }
    }
    
    loadSkins();
    loadConfigs();
}

SkinChangerBackend::~SkinChangerBackend()
{
    saveConfigs();
    if (mem_.hProcess) {
        CloseHandle(mem_.hProcess);
    }
}

std::wstring SkinChangerBackend::handleMessage(const std::wstring& message)
{
    std::wstring cmd = L"";
    size_t cmdPos = message.find(L"\"command\":\"");
    if (cmdPos != std::wstring::npos) {
        size_t start = cmdPos + 11;
        size_t end = message.find(L"\"", start);
        if (end != std::wstring::npos) {
            cmd = message.substr(start, end - start);
        }
    } else {
        if (message.find(L"getSkins") != std::wstring::npos) cmd = L"getSkins";
        else if (message.find(L"getActiveSkins") != std::wstring::npos) cmd = L"getActiveSkins";
        else if (message.find(L"getConfigs") != std::wstring::npos) cmd = L"getConfigs";
        else if (message.find(L"checkGameStatus") != std::wstring::npos) cmd = L"checkGameStatus";
        else if (message.find(L"injectSkins") != std::wstring::npos) cmd = L"injectSkins";
        else if (message.find(L"restoreOriginalSkins") != std::wstring::npos) cmd = L"restoreOriginalSkins";
        else if (message.find(L"getSettings") != std::wstring::npos) cmd = L"getSettings";
        else if (message.find(L"getCategories") != std::wstring::npos) cmd = L"getCategories";
        else if (message.find(L"getReplaceableWeapons") != std::wstring::npos) cmd = L"getReplaceableWeapons";
    }

    std::wstring response;

    if (cmd == L"getSkins") response = getSkins();
    else if (cmd == L"getActiveSkins") response = getActiveSkins();
    else if (cmd == L"getConfigs") response = getConfigs();
    else if (cmd == L"checkGameStatus") response = checkGameStatus();
    else if (cmd == L"injectSkins") response = injectSkins();
    else if (cmd == L"restoreOriginalSkins") response = restoreOriginalSkins();
    else if (cmd == L"getSettings") response = getSettings();
    else if (cmd == L"getCategories") response = getCategories();
    else if (cmd == L"getReplaceableWeapons") response = getReplaceableWeapons();
    
    else if (cmd == L"addSkin") {
        size_t dataStart = message.find(L"\"data\":");
        if (dataStart != std::wstring::npos) {
            size_t braceStart = message.find(L"{", dataStart);
            size_t braceEnd = message.rfind(L"}");
            if (braceStart != std::wstring::npos && braceEnd != std::wstring::npos) {
                response = addSkin(message.substr(braceStart, braceEnd - braceStart + 1));
            } else {
                return createResponse(false, L"null", L"Invalid addSkin data");
            }
        } else {
            return createResponse(false, L"null", L"Invalid addSkin data");
        }
    }
    else if (cmd == L"applySkin") {
        size_t idStart = message.find(L"\"id\":\"");
        if (idStart != std::wstring::npos) {
            size_t start = idStart + 6;
            size_t end = message.find(L"\"", start);
            response = applySkin(message.substr(start, end - start));
        } else {
            return createResponse(false, L"null", L"Invalid skin ID");
        }
    }
    else if (cmd == L"removeSkin") {
        size_t idStart = message.find(L"\"id\":\"");
        if (idStart != std::wstring::npos) {
            size_t start = idStart + 6;
            size_t end = message.find(L"\"", start);
            response = removeSkin(message.substr(start, end - start));
        } else {
            return createResponse(false, L"null", L"Invalid skin ID");
        }
    }
    else if (cmd == L"saveConfig") {
         size_t nStart = message.find(L"\"name\":\"");
         if (nStart != std::wstring::npos) {
             size_t start = nStart + 8;
             size_t end = message.find(L"\"", start);
             response = saveConfig(message.substr(start, end - start));
         } else {
             return createResponse(false, L"null", L"Invalid config name");
         }
    }
    else if (cmd == L"loadConfig") {
         size_t idStart = message.find(L"\"configId\":\"");
         if (idStart != std::wstring::npos) {
             size_t start = idStart + 12;
             size_t end = message.find(L"\"", start);
             response = loadConfig(message.substr(start, end - start));
         } else {
             return createResponse(false, L"null", L"Invalid config ID");
         }
    }
    else if (cmd == L"deleteConfig") {
         size_t idStart = message.find(L"\"id\":\"");
         if (idStart != std::wstring::npos) {
             size_t start = idStart + 6;
             size_t end = message.find(L"\"", start);
             response = deleteConfig(message.substr(start, end - start));
         } else {
             return createResponse(false, L"null", L"Invalid config ID");
         }
    }

    else if (cmd == L"getSkinsByCategory") {
        size_t pos = message.find(L"\"category\":\"");
        if (pos != std::wstring::npos) {
            size_t start = pos + 12;
            size_t end = message.find(L"\"", start);
            response = getSkinsByCategory(message.substr(start, end - start));
        }
    }

    else if (cmd == L"injectCategorizedSkin") {
        std::wstring cat, skinId, srcSig;
        uintptr_t specificAddr = 0;
        size_t p;
        if ((p = message.find(L"\"category\":\"")) != std::wstring::npos) {
            size_t s = p + 12; cat = message.substr(s, message.find(L"\"", s) - s);
        }
        if ((p = message.find(L"\"skinId\":\"")) != std::wstring::npos) {
            size_t s = p + 10; skinId = message.substr(s, message.find(L"\"", s) - s);
        }
        if ((p = message.find(L"\"sourceSig\":\"")) != std::wstring::npos) {
            size_t s = p + 13; srcSig = message.substr(s, message.find(L"\"", s) - s);
        }
        if ((p = message.find(L"\"address\":")) != std::wstring::npos) {
            size_t s = p + 10; 
            while (s < message.length() && (message[s] == L' ' || message[s] == L':')) s++;
            
            if (s < message.length()) {
                if (message[s] == L'"') {
                    s++; 
                    size_t end = message.find(L"\"", s);
                    if (end != std::wstring::npos) {
                        std::wstring val = message.substr(s, end - s);
                        try { 
                            if (val.rfind(L"0x", 0) == 0 || val.rfind(L"0X", 0) == 0) val = val.substr(2);
                            specificAddr = std::stoull(val, nullptr, 16);
                        } catch(...) { }
                    }
                } else {
                    size_t end = message.find_first_not_of(L"0123456789", s);
                    std::wstring val = message.substr(s, end - s);
                     try { specificAddr = (uintptr_t)std::stoull(val); } catch(...) {}
                }
            }
        }
        response = injectCategorizedSkin(cat, skinId, srcSig, specificAddr);
    }
    
    else if (cmd == L"getInstances") {
        size_t p = message.find(L"\"signature\":\"");
        if (p != std::wstring::npos) {
            size_t s = p + 13;
            size_t e = message.find(L"\"", s);
            response = getInstances(message.substr(s, e - s));
        }
    }
    
    else if (cmd == L"updateSettings") response = updateSettings(message);

    else {
        return createResponse(false, L"null", L"Unknown command: " + cmd);
    }

    if (!response.empty() && response.front() == L'{') {
        if (response.find(L"\"command\"") == std::wstring::npos) {
            response.insert(1, L"\"command\":\"" + cmd + L"\",");
        }
    }

    return response;

}

std::wstring SkinChangerBackend::getReplaceableWeapons()
{
    if (replaceableWeapons_.empty()) {
        initializeDefaultSkins();
    }
    
    std::wstringstream json;
    json << L"[";
    for (size_t i = 0; i < replaceableWeapons_.size(); ++i)
    {
        const auto& w = replaceableWeapons_[i];
        json << L"{"
             << L"\"id\":\"" << escapeJson(w.id) << L"\","
             << L"\"name\":\"" << escapeJson(w.name) << L"\","
             << L"\"signature\":\"" << escapeJson(w.signature) << L"\","
             << L"\"imagePath\":\"" << escapeJson(w.imagePath) << L"\""
             << L"}";
        if (i < replaceableWeapons_.size() - 1) json << L",";
    }
    json << L"]";
    
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::getInstances(const std::wstring& sourceSignature)
{
    if (!mem_.hProcess) {
        std::vector<std::wstring> emulators = {
            L"HD-Player.exe",          
            L"Bluestacks.exe",
            L"BlueStacks.exe",
            L"dnplayer.exe",           
            L"ldplayer.exe",
            L"LdVBoxHeadless.exe",
            L"Ld9BoxHeadless.exe",
            L"Nox.exe",                
            L"NoxVMHandle.exe",
            L"MEmu.exe",               
            L"MEmuHeadless.exe",
            L"AndroidEmulatorEn.exe",  
            L"AndroidEmulatorEx.exe",
            L"aow_exe.exe",
            L"NemuPlayer.exe",         
            L"MuMuPlayer.exe",
            L"ProjectTitan.exe",       
            L"AndroidProcess.exe"      
        };
        for (const auto& emu : emulators) {
            if (mem_.OpenProcessByName(emu)) break;
        }
    }

    if (!mem_.hProcess) return createResponse(false, L"", L"No emulator found");

    std::vector<std::wstring> patterns;
    patterns.push_back(sourceSignature + L" 01 00 00 00 ?? 00 00 ??");

    std::vector<uintptr_t> allFound;
    for (const auto& p : patterns) {
        std::vector<uintptr_t> found;
        {
            std::lock_guard<std::mutex> lock(scanCacheMutex_);
            if (scanCachePid_ != mem_.processId) {
                scanCache_.clear();
                scanCachePid_ = mem_.processId;
            }
            auto it = scanCache_.find(p);
            if (it != scanCache_.end()) found = it->second;
        }
        if (found.empty()) {
            found = mem_.AoBScanAll(p);
            {
                std::lock_guard<std::mutex> lock(scanCacheMutex_);
                if (scanCachePid_ != mem_.processId) {
                    scanCache_.clear();
                    scanCachePid_ = mem_.processId;
                }
                scanCache_[p] = found;
            }
        }
        allFound.insert(allFound.end(), found.begin(), found.end());
    }

    if (allFound.empty()) {
        const std::wstring p = sourceSignature + L" ?? ?? ?? ??";
        {
            std::lock_guard<std::mutex> lock(scanCacheMutex_);
            if (scanCachePid_ != mem_.processId) {
                scanCache_.clear();
                scanCachePid_ = mem_.processId;
            }
            auto it = scanCache_.find(p);
            if (it != scanCache_.end()) allFound = it->second;
        }
        if (allFound.empty()) {
            allFound = mem_.AoBScanAll(p);
            {
                std::lock_guard<std::mutex> lock(scanCacheMutex_);
                if (scanCachePid_ != mem_.processId) {
                    scanCache_.clear();
                    scanCachePid_ = mem_.processId;
                }
                scanCache_[p] = allFound;
            }
        }
    }

    std::wstringstream json;
    json << L"[";
    for (size_t i = 0; i < allFound.size(); ++i) {
        json << L"\"0x" << std::hex << std::uppercase << allFound[i] << L"\"";
        if (i < allFound.size() - 1) json << L",";
    }
    json << L"]";
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::injectCategorizedSkin(const std::wstring& category, const std::wstring& skinId, const std::wstring& sourceSignature, uintptr_t specificAddress)
{
    std::wstring effectiveCategory = category;
    if (effectiveCategory == L"M4A1-S") effectiveCategory = L"M4A1";

    if (categorizedSkins_.find(effectiveCategory) == categorizedSkins_.end())
        return createResponse(false, L"", L"Category not found: " + category);

    const auto& skins = categorizedSkins_.at(effectiveCategory);
    auto it = std::find_if(skins.begin(), skins.end(), [&](const Skin& s) { return s.id == skinId; });
    
    Skin targetSkin;
    if (it == skins.end()) {
        targetSkin.id = skinId;
        targetSkin.name = skinId;
        targetSkin.signature = skinId;
        targetSkin.category = effectiveCategory;
    } else {
        targetSkin = *it;
    }
    
    auto availIt = std::find_if(availableSkins_.begin(), availableSkins_.end(), 
        [&](const Skin& s) { return s.id == targetSkin.id; });
    
    if (availIt == availableSkins_.end()) {
        Skin s = targetSkin;
        s.enabled = true;
        
        if (s.rarity.empty() || s.rarity == L"Default") {
            if (effectiveCategory == L"Knifes" || effectiveCategory == L"Gloves") {
                s.rarity = L"Arcane";
            } else if (s.name.find(L"Dragon") != std::wstring::npos || 
                       s.name.find(L"Gold") != std::wstring::npos ||
                       s.name.find(L"Legendary") != std::wstring::npos) {
                s.rarity = L"Legendary";
            }
        }
        
        availableSkins_.push_back(s);
    } else {
        availIt->enabled = true;
        if (availIt->rarity.empty() || availIt->rarity == L"Default") {
            if (effectiveCategory == L"Knifes" || effectiveCategory == L"Gloves") {
                availIt->rarity = L"Arcane";
            }
        }
    }


    auto activeIt = std::find_if(activeSkins_.begin(), activeSkins_.end(), 
        [&](const Skin& s) { return s.id == targetSkin.id; });
    if (activeIt == activeSkins_.end()) {
        activeSkins_.push_back(targetSkin);
    }

    saveSkins(); 

    std::thread([this, effectiveCategory, skinId, sourceSignature, targetSkin, specificAddress]() {
        {
            std::lock_guard<std::mutex> lock(scanCacheMutex_);
            pickedAddrCache_.clear();
        }

        if (!mem_.hProcess) {
            std::vector<std::wstring> emulators = { 
                L"HD-Player.exe",          
                L"Bluestacks.exe",
                L"BlueStacks.exe",
                L"dnplayer.exe",           
                L"ldplayer.exe",
                L"LdVBoxHeadless.exe",
                L"Ld9BoxHeadless.exe",
                L"Nox.exe",                
                L"NoxVMHandle.exe",
                L"MEmu.exe",               
                L"MEmuHeadless.exe",
                L"AndroidEmulatorEn.exe",  
                L"AndroidEmulatorEx.exe",
                L"aow_exe.exe",
                L"NemuPlayer.exe",         
                L"MuMuPlayer.exe",
                L"ProjectTitan.exe",       
                L"AndroidProcess.exe"      
            };
            
            bool attached = false;
            for (const auto& emu : emulators) {
                 if (mem_.OpenProcessByName(emu)) {
                     attached = true;
                     break;
                 }
            }
            
            if (!attached) {
                return;
            }
        }

        std::vector<unsigned char> targetIdBytes = parseSignature(targetSkin.signature);
        std::vector<unsigned char> sourceIdBytes = parseSignature(sourceSignature);

        if (targetIdBytes.size() >= 4) targetIdBytes.resize(4);
        if (sourceIdBytes.size() >= 4) sourceIdBytes.resize(4);

        if (targetIdBytes.size() != 4 || sourceIdBytes.size() != 4) {
            return;
        }

        if (specificAddress) {
            const auto before = mem_.ReadBytes(specificAddress, 12);
            if (before.size() < 12) {
                return;
            }

            std::vector<unsigned char> patch = before;
            for (size_t i = 0; i < 4; ++i) patch[i] = targetIdBytes[i];
            patch[4] = 0x01; patch[5] = 0x00; patch[6] = 0x00; patch[7] = 0x00;

            if (!mem_.WriteBytes(specificAddress, patch)) {
                return;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(20));
            const auto after = mem_.ReadBytes(specificAddress, 12);
        } else {
            const std::wstring pattern = sourceSignature + L" 01 00 00 00 ?? 00 00 ??";

            uintptr_t cachedPicked = 0;
            {
                std::lock_guard<std::mutex> lock(scanCacheMutex_);
                if (scanCachePid_ != mem_.processId) {
                    scanCache_.clear();
                    pickedAddrCache_.clear();
                    scanCachePid_ = mem_.processId;
                }
                auto it = pickedAddrCache_.find(pattern);
                if (it != pickedAddrCache_.end()) cachedPicked = it->second;
            }

            if (cachedPicked) {
                const auto before = mem_.ReadBytes(cachedPicked, 12);
                bool matches = (before.size() == 12);
                if (matches) {
                    for (size_t i = 0; i < 4; ++i) {
                        if (before[i] != sourceIdBytes[i]) { matches = false; break; }
                    }
                }

                if (matches) {
                    std::vector<unsigned char> patch = before;
                    for (size_t i = 0; i < 4; ++i) patch[i] = targetIdBytes[i];
                    patch[4] = 0x01; patch[5] = 0x00; patch[6] = 0x00; patch[7] = 0x00;

                    if (mem_.WriteBytes(cachedPicked, patch)) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(20));
                        const auto after = mem_.ReadBytes(cachedPicked, 12);
                        if (after.size() == 12 && after == patch) {
                            return;
                        }
                    }
                }

                {
                    std::lock_guard<std::mutex> lock(scanCacheMutex_);
                    pickedAddrCache_.erase(pattern);
                }
            }

            std::vector<uintptr_t> addresses;
            {
                std::lock_guard<std::mutex> lock(scanCacheMutex_);
                if (scanCachePid_ != mem_.processId) {
                    scanCache_.clear();
                    pickedAddrCache_.clear();
                    scanCachePid_ = mem_.processId;
                }
                auto it = scanCache_.find(pattern);
                if (it != scanCache_.end()) addresses = it->second;
            }

            if (addresses.empty()) {
                addresses = mem_.AoBScanAll(pattern);
                {
                    std::lock_guard<std::mutex> lock(scanCacheMutex_);
                    if (scanCachePid_ != mem_.processId) {
                        scanCache_.clear();
                        scanCachePid_ = mem_.processId;
                    }
                    scanCache_[pattern] = addresses;
                }
            }
            if (addresses.empty()) {
            } else {
                std::sort(addresses.begin(), addresses.end());
                const uintptr_t pickedAddr = addresses[0];

                {
                    std::lock_guard<std::mutex> lock(scanCacheMutex_);
                    if (scanCachePid_ != mem_.processId) {
                        scanCache_.clear();
                        pickedAddrCache_.clear();
                        scanCachePid_ = mem_.processId;
                    }
                    pickedAddrCache_[pattern] = pickedAddr;
                }

                bool updated = false;
                const uintptr_t addr = pickedAddr;
                const auto before = mem_.ReadBytes(addr, 12);

                
                if (before.size() == 12) {
                    bool matches = true;
                    for (size_t i = 0; i < 4; ++i) {
                        if (before[i] != sourceIdBytes[i]) { matches = false; break; }
                    }

                    if (matches) {
                        std::vector<unsigned char> patch = before;
                        for (size_t i = 0; i < 4; ++i) patch[i] = targetIdBytes[i];
                        patch[4] = 0x01; patch[5] = 0x00; patch[6] = 0x00; patch[7] = 0x00;

                        if (mem_.WriteBytes(addr, patch)) {
                            const int VERIFY_MS[] = { 30, 120 };
                            bool stable = true;
                            for (int ms : VERIFY_MS) {
                                std::this_thread::sleep_for(std::chrono::milliseconds(ms));
                                const auto after = mem_.ReadBytes(addr, 12);
                                if (after.size() != 12 || after != patch) {
                                    stable = false;
                                    break;
                                }
                            }

                            if (stable) {
                                updated = true;
                            }
                        }
                    }
                }

                {
                    std::lock_guard<std::mutex> lock(scanCacheMutex_);
                    if (scanCache_.find(pattern) != scanCache_.end()) {
                        auto& vec = scanCache_[pattern];
                        auto it = std::find(vec.begin(), vec.end(), pickedAddr);
                        if (it != vec.end()) {
                            vec.erase(it);
                        }
                        if (vec.empty()) {
                            scanCache_.erase(pattern);
                        }
                    }
                    pickedAddrCache_.erase(pattern); 
                }
            }
        }
    }).detach();

    std::wstringstream msg;
    if (specificAddress) msg << L"Injecting " << targetSkin.name << L" into specific memory slot...";
    else msg << L"Scanning memory for all instances... Check utopia_log.txt for results.";
    
    return createResponse(true, L"\"" + escapeJson(msg.str()) + L"\"");
}

std::wstring SkinChangerBackend::getSkins()
{
    std::wstringstream json;
    json << L"[";
    
    for (size_t i = 0; i < availableSkins_.size(); ++i)
    {
        const auto& skin = availableSkins_[i];
        json << L"{"
             << L"\"id\":\"" << escapeJson(skin.id) << L"\","
             << L"\"name\":\"" << escapeJson(skin.name) << L"\","
             << L"\"category\":\"" << escapeJson(skin.category) << L"\","
             << L"\"rarity\":\"" << escapeJson(skin.rarity) << L"\","
             << L"\"imagePath\":\"" << escapeJson(skin.imagePath) << L"\","
             << L"\"enabled\":" << (skin.enabled ? L"true" : L"false")
             << L"}";
        
        if (i < availableSkins_.size() - 1)
            json << L",";
    }
    
    json << L"]";
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::addSkin(const std::wstring& skinJson)
{
    
    Skin newSkin;
    newSkin.enabled = false;
    
    auto getValue = [&](const std::wstring& key) -> std::wstring {
        size_t keyPos = skinJson.find(L"\"" + key + L"\":");
        if (keyPos == std::wstring::npos) return L"";
        size_t valStart = skinJson.find(L"\"", keyPos + key.length() + 3) + 1;
        size_t valEnd = skinJson.find(L"\"", valStart);
        return skinJson.substr(valStart, valEnd - valStart);
    };

    newSkin.id = getValue(L"id");
    newSkin.name = getValue(L"name");
    newSkin.category = getValue(L"category");
    newSkin.rarity = getValue(L"rarity");
    newSkin.imagePath = getValue(L"imagePath");

    if (newSkin.id.empty() || newSkin.name.empty()) {
        return createResponse(false, L"", L"Invalid skin data: missing id or name");
    }

    auto it = std::find_if(availableSkins_.begin(), availableSkins_.end(),
        [&](const Skin& s) { return s.id == newSkin.id; });
    
    if (it != availableSkins_.end()) {
        return createResponse(false, L"", L"Skin ID already exists");
    }

    availableSkins_.push_back(newSkin);
    saveSkins(); 

    return createResponse(true, L"Skin added successfully");
}

std::wstring SkinChangerBackend::applySkin(const std::wstring& skinId)
{
    auto it = std::find_if(availableSkins_.begin(), availableSkins_.end(),
        [&skinId](const Skin& skin) { return skin.id == skinId; });
    
    if (it != availableSkins_.end())
    {
        auto activeIt = std::find_if(activeSkins_.begin(), activeSkins_.end(),
            [&skinId](const Skin& skin) { return skin.id == skinId; });
        
        if (activeIt == activeSkins_.end())
        {
            activeSkins_.push_back(*it);
            it->enabled = true;
            
            if (autoInject_) {
                injectSkins();
            }
            
            return createResponse(true, L"Skin applied successfully");
        }
        else
        {
            return createResponse(false, L"", L"Skin is already active");
        }
    }
    
    return createResponse(false, L"", L"Skin not found");
}

std::wstring SkinChangerBackend::removeSkin(const std::wstring& skinId)
{
    auto it = std::find_if(activeSkins_.begin(), activeSkins_.end(),
        [&skinId](const Skin& skin) { return skin.id == skinId; });
    
    if (it != activeSkins_.end())
    {
        std::wstring skinName = it->name;
        std::wstring skinId = it->id;
        std::wstring skinSig = it->signature;
        activeSkins_.erase(it);
        
        auto availIt = std::find_if(availableSkins_.begin(), availableSkins_.end(),
            [&skinId](const Skin& skin) { return skin.id == skinId; });
        if (availIt != availableSkins_.end())
        {
            availIt->enabled = false;
        }
        
        saveSkins();

        std::thread([this, skinSig]() {
             if (!mem_.hProcess) return;

             std::vector<unsigned char> injectedIdBytes = parseSignature(skinSig);
             if (injectedIdBytes.size() >= 4) injectedIdBytes.resize(4);
             
             std::wstring pattern = skinSig.substr(0, 11) + L" 01 00 00 00 ?? 00 00 ??";
             std::vector<uintptr_t> addresses = mem_.AoBScanAll(pattern);
             
             if (!addresses.empty()) {
                 for (uintptr_t addr : addresses) {
                     auto before = mem_.ReadBytes(addr, 12);
                     if (before.size() == 12) {
                         auto patch = before;
                         patch[0] = 0; patch[1] = 0; patch[2] = 0; patch[3] = 0;
                         if (mem_.WriteBytes(addr, patch)) {
                         }
                     }
                 }
             } else {
             }
        }).detach();

        return createResponse(true, L"\"Skin removed and memory rollback triggered\"");
    }

    
    return createResponse(false, L"", L"Skin is not active");
}

std::wstring SkinChangerBackend::getActiveSkins()
{
    std::wstringstream json;
    json << L"[";
    
    for (size_t i = 0; i < activeSkins_.size(); ++i)
    {
        const auto& skin = activeSkins_[i];
        json << L"{"
             << L"\"id\":\"" << escapeJson(skin.id) << L"\","
             << L"\"name\":\"" << escapeJson(skin.name) << L"\","
             << L"\"category\":\"" << escapeJson(skin.category) << L"\","
             << L"\"rarity\":\"" << escapeJson(skin.rarity) << L"\","
             << L"\"imagePath\":\"" << escapeJson(skin.imagePath) << L"\""
             << L"}";
        
        if (i < activeSkins_.size() - 1)
            json << L",";
    }
    
    json << L"]";
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::getConfigs()
{
    std::wstringstream json;
    json << L"[";
    
    for (size_t i = 0; i < configs_.size(); ++i)
    {
        const auto& config = configs_[i];
        json << L"{"
             << L"\"id\":\"" << escapeJson(std::to_wstring(i)) << L"\","
             << L"\"name\":\"" << escapeJson(config.name) << L"\","
             << L"\"createdDate\":\"" << escapeJson(config.createdDate) << L"\","
             << L"\"isActive\":" << (config.isActive ? L"true" : L"false") << L","
             << L"\"skinsCount\":" << config.skins.size()
             << L"}";
        
        if (i < configs_.size() - 1)
            json << L",";
    }
    
    json << L"]";
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::saveConfig(const std::wstring& configName)
{
    Config newConfig;
    newConfig.name = configName;
    newConfig.skins = activeSkins_;
    newConfig.isActive = false;
    
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    std::tm time_info;
    localtime_s(&time_info, &time_t);
    std::wstringstream timeStream;
    timeStream << std::put_time(&time_info, L"%Y-%m-%d %H:%M:%S");
    newConfig.createdDate = timeStream.str();
    
    configs_.push_back(newConfig);
    saveConfigs();
    
    return createResponse(true, L"Configuration saved successfully");
}

std::wstring SkinChangerBackend::loadConfig(const std::wstring& configId)
{
    try
    {
        size_t index = std::stoul(configId);
        if (index < configs_.size())
        {
            activeSkins_.clear();
            for (auto& skin : availableSkins_)
            {
                skin.enabled = false;
            }
            
            const auto& loadedConfig = configs_[index];
            activeSkins_ = loadedConfig.skins;
            
            for (const auto& activeSkin : activeSkins_)
            {
                auto it = std::find_if(availableSkins_.begin(), availableSkins_.end(),
                    [&activeSkin](const Skin& skin) { return skin.id == activeSkin.id; });
                if (it != availableSkins_.end())
                {
                    it->enabled = true;
                }
            }
            
            for (auto& config : configs_)
            {
                config.isActive = false;
            }
            configs_[index].isActive = true;
            
            return createResponse(true, L"Configuration loaded successfully");
        }
    }
    catch (...)
    {
        return createResponse(false, L"", L"Invalid configuration ID");
    }
    
    return createResponse(false, L"", L"Configuration not found");
}

std::wstring SkinChangerBackend::deleteConfig(const std::wstring& configId)
{
    try
    {
        size_t index = std::stoul(configId);
        if (index < configs_.size())
        {
            configs_.erase(configs_.begin() + index);
            saveConfigs();
            return createResponse(true, L"Configuration deleted successfully");
        }
    }
    catch (...)
    {
        return createResponse(false, L"", L"Invalid configuration ID");
    }
    
    return createResponse(false, L"", L"Configuration not found");
}

std::wstring SkinChangerBackend::checkGameStatus()
{
    bool gameRunning = false; 
    

    std::wstringstream json;
    json << L"{"
         << L"\"running\":" << (gameRunning ? L"true" : L"false") << L","
         << L"\"version\":\"1.0.0\"" << L","
         << L"\"processId\":" << (gameRunning ? L"1234" : L"0")
         << L"}";
    
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::injectSkins()
{
    if (!mem_.hProcess) {
    }

    if (mem_.hProcess) {
        return createResponse(true, L"Skins injected (Memory Wrote)");
    }

    return createResponse(true, L"Skins injected successfully");
}

std::wstring SkinChangerBackend::restoreOriginalSkins()
{
    activeSkins_.clear();
    for (auto& skin : availableSkins_)
    {
        skin.enabled = false;
    }
    
    
    return createResponse(true, L"Original skins restored");
}

std::wstring SkinChangerBackend::getSettings()
{
    std::wstringstream json;
    json << L"{"
         << L"\"autoInject\":" << (autoInject_ ? L"true" : L"false") << L","
         << L"\"autoRestore\":" << (autoRestore_ ? L"true" : L"false") << L","
         << L"\"gamePath\":\"" << escapeJson(gamePath_) << L"\""
         << L"}";
    
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::updateSettings(const std::wstring& settings)
{
    if (settings.find(L"\"autoInject\":true") != std::wstring::npos)
    {
        autoInject_ = true;
    }
    else if (settings.find(L"\"autoInject\":false") != std::wstring::npos)
    {
        autoInject_ = false;
    }
    
    if (settings.find(L"\"autoRestore\":true") != std::wstring::npos)
    {
        autoRestore_ = true;
    }
    else if (settings.find(L"\"autoRestore\":false") != std::wstring::npos)
    {
        autoRestore_ = false;
    }
    
    return createResponse(true, L"Settings updated successfully");
}

std::wstring SkinChangerBackend::createResponse(bool success, const std::wstring& data, const std::wstring& error)
{
    std::wstringstream json;
    json << L"{"
         << L"\"success\":" << (success ? L"true" : L"false") << L","
         << L"\"data\":" << (data.empty() ? L"null" : data) << L","
         << L"\"error\":\"" << escapeJson(error) << L"\""
         << L"}";
    
    return json.str();
}

std::wstring SkinChangerBackend::escapeJson(const std::wstring& input)
{
    std::wstring escaped;
    escaped.reserve(input.size());
    
    for (wchar_t c : input)
    {
        switch (c)
        {
        case L'\\': escaped += L"\\\\"; break;
        case L'"': escaped += L"\\\""; break;
        case L'\n': escaped += L"\\n"; break;
        case L'\r': escaped += L"\\r"; break;
        case L'\t': escaped += L"\\t"; break;
        default: escaped += c; break;
        }
    }
    
    return escaped;
}

void SkinChangerBackend::initializeDefaultSkins()
{
    availableSkins_.clear();
    replaceableWeapons_.clear();

    replaceableWeapons_.push_back({L"m40_cursedfire", L"M40 | Cursed Fire", L"29 C7 00 00", L""});
    replaceableWeapons_.push_back({L"sm1014_blaster", L"SM1014 | Blaster", L"A6 AF 00 00", L""});
    replaceableWeapons_.push_back({L"usp_fiend", L"USP | Fiend", L"B4 2E 00 00", L""});
    replaceableWeapons_.push_back({L"m60_turret", L"M60 | Turret", L"96 B9 00 00", L""});
    replaceableWeapons_.push_back({L"sm1014_bolt", L"SM1014 | Bolt", L"E6 AF 00 00", L""});
    replaceableWeapons_.push_back({L"m40_impale", L"M40 | Impale", L"19 C7 00 00", L""});
    replaceableWeapons_.push_back({L"p90_jungle", L"P90 | Jungle", L"EE A9 00 00", L""});
    replaceableWeapons_.push_back({L"g22_scale", L"G22 | Scale", L"B9 2A 00 00", L""});
    replaceableWeapons_.push_back({L"m16_acidcarbon", L"M16 | Acid Carbon", L"E9 B7 00 00", L""});
    replaceableWeapons_.push_back({L"deagle_glory", L"Deagle | Glory", L"58 24 00 00", L""});
    replaceableWeapons_.push_back({L"ump45_coldlead", L"UMP45 | Cold Lead", L"A1 B3 00 00", L""});
    replaceableWeapons_.push_back({L"m110_vein", L"M110 | Vein", L"69 C9 00 00", L""});
}

void SkinChangerBackend::loadConfigs()
{
    configs_.clear();
}

void SkinChangerBackend::saveConfigs()
{
}

void SkinChangerBackend::loadSkins()
{
    return;
    
    std::wifstream file("skins.txt");
    if (file.is_open()) {
        std::wstring line;
        int updatedCount = 0;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            std::wstringstream ss(line);
            std::wstring id, name, category, rarity, imagePath, enabledStr;
            
            std::getline(ss, id, L'\t');
            std::getline(ss, name, L'\t');
            std::getline(ss, category, L'\t');
            std::getline(ss, rarity, L'\t');
            std::getline(ss, imagePath, L'\t');
            std::getline(ss, enabledStr, L'\t');

            if (id.empty()) continue;

            auto it = std::find_if(availableSkins_.begin(), availableSkins_.end(),
                [&](const Skin& s) { return s.id == id; });
            
            if (it != availableSkins_.end()) {
                it->enabled = (enabledStr == L"1");
                if (it->enabled) {
                    auto activeIt = std::find_if(activeSkins_.begin(), activeSkins_.end(),
                        [&](const Skin& s) { return s.id == id; });
                    if (activeIt == activeSkins_.end()) {
                        activeSkins_.push_back(*it);
                    }
                }
                updatedCount++;
            }
        }
        file.close();
    }
}


void SkinChangerBackend::saveSkins()
{
    return;
    
    std::wofstream file("skins.txt");
    if (file.is_open()) {
        for (const auto& skin : availableSkins_) {
            file << skin.id << L"\t" 
                 << skin.name << L"\t" 
                 << skin.category << L"\t" 
                 << skin.rarity << L"\t" 
                 << skin.imagePath << L"\t" 
                 << (skin.enabled ? L"1" : L"0") << L"\n";

        }
        file.close();
    }
}


void SkinChangerBackend::loadSignatures()
{
    categorizedSkins_.clear();
    categoryOrder_.clear();

    std::vector<std::wstring> order = {
        L"G22", L"USP", L"Berettas", L"P350", L"TEC9", L"Five-Seven", L"Deagle", L"Fabm", L"SM1014",
        L"AKR", L"AKR12", L"M4", L"M4A1", L"VAL", L"FNFAL", L"FAMAS", L"Akimbo Uzi", L"MP7", L"MP5",
        L"UMP45", L"MAC10", L"SPAS", L"M60", L"M16", L"M40", L"M110", L"AWM", L"Knifes", L"Gloves"
    };
    categoryOrder_ = order;

    auto vecToSig = [](const std::vector<unsigned char>& v) -> std::wstring {
        std::wstringstream ss;
        for (size_t i = 0; i < v.size(); ++i) {
            ss << std::hex << std::setw(2) << std::setfill(L'0') << (int)v[i];
            if (i < v.size() - 1) ss << L" ";
        }
        return ss.str();
    };

    for (const auto& kv : embeddedSignatures) {
        const std::wstring& ident = kv.first;
        const std::vector<unsigned char>& sigBytes = kv.second;
        std::wstring fullSig = vecToSig(sigBytes);

        std::wstring category = L"Unknown";
        if (ident.find(L"G22") == 0) category = L"G22";
        else if (ident.find(L"USP") == 0) category = L"USP";
        else if (ident.find(L"Beretta") == 0) category = L"Berettas";
        else if (ident.find(L"P350") == 0) category = L"P350";
        else if (ident.find(L"TEC9") == 0) category = L"TEC9";
        else if (ident.find(L"Five") == 0 || ident.find(L"5") == 0) category = L"Five-Seven";
        else if (ident.find(L"Deagle") == 0 || ident.find(L"DesertEagle") == 0) category = L"Deagle";
        else if (ident.find(L"Fabm") == 0) category = L"Fabm";
        else if (ident.find(L"SM1014") == 0) category = L"SM1014";
        else if (ident.find(L"AKR12") == 0) category = L"AKR12";
        else if (ident.find(L"AKR") == 0) category = L"AKR";
        else if (ident.find(L"M4A1") == 0) category = L"M4A1";
        else if (ident.find(L"M4") == 0) category = L"M4";
        else if (ident.find(L"VAL") == 0) category = L"VAL";
        else if (ident.find(L"FNFAL") == 0) category = L"FNFAL";
        else if (ident.find(L"FAMAS") == 0) category = L"FAMAS";
        else if (ident.find(L"Akimbo") == 0 || ident.find(L"Uzi") == 0) category = L"Akimbo Uzi";
        else if (ident.find(L"MP7") == 0) category = L"MP7";
        else if (ident.find(L"MP5") == 0) category = L"MP5";
        else if (ident.find(L"UMP45") == 0) category = L"UMP45";
        else if (ident.find(L"MAC10") == 0) category = L"MAC10";
        else if (ident.find(L"SPAS") == 0) category = L"SPAS";
        else if (ident.find(L"M60") == 0) category = L"M60";
        else if (ident.find(L"M16") == 0) category = L"M16";
        else if (ident.find(L"M40") == 0) category = L"M40";
        else if (ident.find(L"M110") == 0) category = L"M110";
        else if (ident.find(L"AWM") == 0) category = L"AWM";
        else if (ident.find(L"Knife") != std::wstring::npos || ident.find(L"Karambit") != std::wstring::npos || ident.find(L"Butterfly") != std::wstring::npos || ident.find(L"Flip") != std::wstring::npos || ident.find(L"Kunai") != std::wstring::npos || ident.find(L"Scorpion") != std::wstring::npos || ident.find(L"Mantis") != std::wstring::npos || ident.find(L"Tanto") != std::wstring::npos || ident.find(L"Dagger") != std::wstring::npos || ident.find(L"Kukri") != std::wstring::npos || ident.find(L"Stilet") != std::wstring::npos || ident.find(L"Fang") != std::wstring::npos || ident.find(L"Sting") != std::wstring::npos) category = L"Knifes";
        else if (ident.find(L"Glove") != std::wstring::npos) category = L"Gloves";

        std::wstring displayName = ident;
        std::replace(displayName.begin(), displayName.end(), L'_', L' ');
        if (category == L"Gloves") {
            std::wstring rest = ident;
            const std::wstring p1 = L"Gloves_";
            const std::wstring p2 = L"Gloves";
            if (rest.rfind(p1, 0) == 0) rest = rest.substr(p1.size());
            else if (rest.rfind(p2, 0) == 0) rest = rest.substr(p2.size());

            std::replace(rest.begin(), rest.end(), L'_', L' ');
            std::wstring pretty;
            for (size_t i = 0; i < rest.size(); ++i) {
                const wchar_t c = rest[i];
                const bool isUpper = (c >= L'A' && c <= L'Z');
                const bool prevIsLower = (i > 0) && (rest[i-1] >= L'a' && rest[i-1] <= L'z');
                const bool prevIsDigit = (i > 0) && (rest[i-1] >= L'0' && rest[i-1] <= L'9');
                if (isUpper && (prevIsLower || prevIsDigit) && !pretty.empty() && pretty.back() != L' ') pretty.push_back(L' ');
                pretty.push_back(c);
            }
            std::wstring cleaned;
            bool lastSpace = false;
            for (wchar_t c : pretty) {
                if (c == L' ') {
                    if (!lastSpace) cleaned.push_back(c);
                    lastSpace = true;
                } else {
                    cleaned.push_back(c);
                    lastSpace = false;
                }
            }
            while (!cleaned.empty() && cleaned.front() == L' ') cleaned.erase(cleaned.begin());
            while (!cleaned.empty() && cleaned.back() == L' ') cleaned.pop_back();
            pretty = cleaned;
            displayName = L"Gloves | " + pretty;
        } else {
            const size_t sp = displayName.find(L' ');
            if (sp != std::wstring::npos) {
                displayName.replace(sp, 1, L" | ");
            }
        }


        std::wstring nameLower = displayName;
        for (auto& c : nameLower) c = (wchar_t)::towlower(c);
        std::wstring rarity = L"Default";
        if (category == L"Knifes" || category == L"Gloves") {
            rarity = L"Arcane";
        } else if (nameLower.find(L"dragon") != std::wstring::npos || nameLower.find(L"gold") != std::wstring::npos || nameLower.find(L"treasure") != std::wstring::npos) {
            rarity = L"Arcane";
        } else if (nameLower.find(L"stattrack") != std::wstring::npos || nameLower.find(L"legendary") != std::wstring::npos || nameLower.find(L"raider") != std::wstring::npos || nameLower.find(L"ancient") != std::wstring::npos) {
            rarity = L"Legendary";
        } else if (nameLower.find(L"epic") != std::wstring::npos || nameLower.find(L"curse") != std::wstring::npos || nameLower.find(L"fiend") != std::wstring::npos) {
            rarity = L"Epic";
        } else if (nameLower.find(L"rare") != std::wstring::npos || nameLower.find(L"carbon") != std::wstring::npos) {
            rarity = L"Rare";
        }

        std::wstringstream idss;
        for (int i = 0; i < 4 && i < (int)sigBytes.size(); ++i) {
            idss << std::hex << std::setw(2) << std::setfill(L'0') << (int)sigBytes[i];
            if (i < 3) idss << L" ";
        }
        std::wstring id = idss.str();

        Skin skin;
        skin.name = displayName;
        skin.id = id;
        skin.category = category;
        skin.signature = fullSig;
        skin.rarity = rarity;
        skin.enabled = false;

        categorizedSkins_[category].push_back(skin);
    }
}

std::wstring SkinChangerBackend::getSkinsByCategory(const std::wstring& category)
{
    std::wstring effectiveCategory = category;
    if (effectiveCategory == L"M4A1-S") effectiveCategory = L"M4A1";

    if (categorizedSkins_.find(effectiveCategory) == categorizedSkins_.end()) {
        return createResponse(false, L"", L"Category not found: " + category);
    }

    std::wstringstream json;
    json << L"[";
    const auto& skins = categorizedSkins_.at(effectiveCategory);
    for (size_t i = 0; i < skins.size(); ++i)
    {
        const auto& skin = skins[i];
        json << L"{"
             << L"\"id\":\"" << escapeJson(skin.id) << L"\","
             << L"\"name\":\"" << escapeJson(skin.name) << L"\","
             << L"\"category\":\"" << escapeJson(skin.category) << L"\","
             << L"\"rarity\":\"" << escapeJson(skin.rarity) << L"\","
             << L"\"signature\":\"" << escapeJson(skin.signature) << L"\""
             << L"}";
        if (i < skins.size() - 1) json << L",";
    }
    json << L"]";
    return createResponse(true, json.str());
}

std::wstring SkinChangerBackend::getCategories()
{
    std::wstringstream json;
    json << L"[";
    for (size_t i = 0; i < categoryOrder_.size(); ++i)
    {
        json << L"\"" << escapeJson(categoryOrder_[i]) << L"\"";
        if (i < categoryOrder_.size() - 1) json << L",";
    }
    json << L"]";
    return createResponse(true, json.str());
}

std::vector<unsigned char> SkinChangerBackend::parseSignature(const std::wstring& sigStr)
{
    std::vector<unsigned char> bytes;
    std::wstringstream ss(sigStr);
    std::wstring byteStr;
    while (ss >> byteStr)
    {
        if (byteStr == L"??" || byteStr == L"?") {
            bytes.push_back(0); 
        } else {
            bytes.push_back((unsigned char)std::stoul(byteStr, nullptr, 16));
        }
    }
    return bytes;
}

bool SkinChangerBackend::MemoryManager::OpenProcessByName(const std::wstring& name)
{
    if (hProcess) Close();

    PROCESSENTRY32W pe32;
    pe32.dwSize = sizeof(pe32);

    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) return false;

    bool found = false;
    if (Process32FirstW(hSnapshot, &pe32)) {
        do {
            if (_wcsicmp(pe32.szExeFile, name.c_str()) == 0) {
                processId = pe32.th32ProcessID;
                hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
                if (hProcess) found = true;
                break;
            }
        } while (Process32NextW(hSnapshot, &pe32));
    }

    CloseHandle(hSnapshot);
    return found;
}

void SkinChangerBackend::MemoryManager::Close()
{
    if (hProcess) {
        CloseHandle(hProcess);
        hProcess = nullptr;
    }
    processId = 0;
}

std::vector<uintptr_t> SkinChangerBackend::MemoryManager::AoBScanAll(const std::wstring& patternStr)
{
    std::vector<uintptr_t> foundAddresses;
    if (!hProcess) return foundAddresses;

    std::vector<unsigned char> pattern;
    std::vector<bool> isWildcard;
    std::wstringstream ss(patternStr);
    std::wstring byteStr;

    while (ss >> byteStr) {
        if (byteStr == L"??" || byteStr == L"?") {
            pattern.push_back(0);
            isWildcard.push_back(true);
        } else {
            pattern.push_back((unsigned char)std::stoul(byteStr, nullptr, 16));
            isWildcard.push_back(false);
        }
    }

    if (pattern.empty()) return foundAddresses;

    SYSTEM_INFO si;
    GetSystemInfo(&si);
    uintptr_t start = (uintptr_t)si.lpMinimumApplicationAddress;
    uintptr_t end = (uintptr_t)si.lpMaximumApplicationAddress;

    MEMORY_BASIC_INFORMATION mbi;
    std::vector<unsigned char> buffer;

    for (uintptr_t curr = start; curr < end; ) {
        if (!VirtualQueryEx(hProcess, (LPCVOID)curr, &mbi, sizeof(mbi))) break;

        const DWORD prot = mbi.Protect;
        const bool isWritable =
            (prot & PAGE_READWRITE) ||
            (prot & PAGE_WRITECOPY) ||
            (prot & PAGE_EXECUTE_READWRITE) ||
            (prot & PAGE_EXECUTE_WRITECOPY);

        bool isAccessible = (mbi.State == MEM_COMMIT) &&
                           ((mbi.Type == MEM_PRIVATE) || (mbi.Type == MEM_MAPPED)) &&
                           isWritable &&
                           !(prot & PAGE_GUARD) &&
                           !(prot & PAGE_NOACCESS);

        if (isAccessible) {
            buffer.resize(mbi.RegionSize);
            SIZE_T bytesRead;
            if (ReadProcessMemory(hProcess, mbi.BaseAddress, buffer.data(), mbi.RegionSize, &bytesRead)) {
                unsigned char firstByte = pattern[0];
                unsigned char* pBuffer = buffer.data();
                
                for (size_t i = 0; i <= bytesRead - pattern.size(); ) {
                    unsigned char* pMatch = (unsigned char*)memchr(pBuffer + i, firstByte, bytesRead - i - pattern.size() + 1);
                    if (!pMatch) break;
                    
                    i = pMatch - pBuffer;
                    
                    bool match = true;
                    for (size_t j = 1; j < pattern.size(); ++j) {
                        if (!isWildcard[j] && pBuffer[i + j] != pattern[j]) {
                            match = false;
                            break;
                        }
                    }
                    
                    if (match) {
                        foundAddresses.push_back((uintptr_t)mbi.BaseAddress + i);
                    }
                    i++;
                }
            }
        }
        curr = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    }

    return foundAddresses;
}

uintptr_t SkinChangerBackend::MemoryManager::AoBScan(const std::wstring& patternStr)
{
    auto results = AoBScanAll(patternStr);
    return results.empty() ? 0 : results[0];
}

std::vector<unsigned char> SkinChangerBackend::MemoryManager::ReadBytes(uintptr_t address, size_t size)
{
    std::vector<unsigned char> out;
    if (!hProcess || !address || size == 0) return out;

    out.resize(size);
    SIZE_T bytesRead = 0;
    if (!ReadProcessMemory(hProcess, (LPCVOID)address, out.data(), size, &bytesRead) || bytesRead == 0) {
        out.clear();
        return out;
    }
    out.resize((size_t)bytesRead);
    return out;
}

bool SkinChangerBackend::MemoryManager::WriteBytes(uintptr_t address, const std::vector<unsigned char>& bytes)
{
    if (!hProcess || !address) return false;

    DWORD oldProtect = 0;
    const bool changedProtect = VirtualProtectEx(
        hProcess,
        (LPVOID)address,
        bytes.size(),
        PAGE_EXECUTE_READWRITE,
        &oldProtect);

    SIZE_T written = 0;
    const bool success = WriteProcessMemory(
        hProcess,
        (LPVOID)address,
        bytes.data(),
        (SIZE_T)bytes.size(),
        &written);

    if (changedProtect) {
        DWORD tmp = 0;
        VirtualProtectEx(hProcess, (LPVOID)address, bytes.size(), oldProtect, &tmp);
    }

    return success && (written == bytes.size());
}

int SkinChangerBackend::MemoryManager::WriteBytesAll(const std::vector<uintptr_t>& addresses, const std::vector<unsigned char>& bytes)
{
    int successCount = 0;
    for (uintptr_t addr : addresses) {
        if (WriteBytes(addr, bytes)) {
            successCount++;
        }
    }
    return successCount;
}
