#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <fstream>
#include <filesystem>
#include <thread>
 #include <mutex>
 #include <unordered_map>

struct Skin {
    std::wstring name;
    std::wstring id;
    std::wstring category;
    std::wstring rarity;
    std::wstring imagePath;
    std::wstring signature;
    bool enabled = false;
};

struct ReplaceableWeapon {
    std::wstring id;
    std::wstring name;
    std::wstring signature;
    std::wstring imagePath;
};

struct Config {
    std::wstring name;
    std::vector<Skin> skins;
    std::wstring createdDate;
    bool isActive = false;
};

class SkinChangerBackend {
public:
    SkinChangerBackend();
    ~SkinChangerBackend();

    std::wstring handleMessage(const std::wstring& message);

    std::wstring getSkins();
    std::wstring applySkin(const std::wstring& skinId);
    std::wstring removeSkin(const std::wstring& skinId);
    std::wstring addSkin(const std::wstring& skinJson);
    std::wstring getActiveSkins();
    
    std::wstring getCategories();
    std::wstring getSkinsByCategory(const std::wstring& category);
    std::wstring getReplaceableWeapons();
    std::wstring getInstances(const std::wstring& sourceSignature);
    std::wstring injectCategorizedSkin(const std::wstring& category, const std::wstring& skinId, const std::wstring& sourceSignature, uintptr_t specificAddress = 0);

    std::wstring getConfigs();
    std::wstring saveConfig(const std::wstring& configName);
    std::wstring loadConfig(const std::wstring& configId);
    std::wstring deleteConfig(const std::wstring& configId);

    std::wstring checkGameStatus();
    std::wstring injectSkins();
    std::wstring restoreOriginalSkins();

    std::wstring getSettings();
    std::wstring updateSettings(const std::wstring& settings);

    struct MemoryManager {
        HANDLE hProcess = nullptr;
        DWORD processId = 0;

        bool OpenProcessByName(const std::wstring& name);
        uintptr_t AoBScan(const std::wstring& pattern);
        std::vector<uintptr_t> AoBScanAll(const std::wstring& pattern);
        std::vector<unsigned char> ReadBytes(uintptr_t address, size_t size);
        bool WriteBytes(uintptr_t address, const std::vector<unsigned char>& bytes);
        int WriteBytesAll(const std::vector<uintptr_t>& addresses, const std::vector<unsigned char>& bytes);
        void Close();
    };

private:
    std::wstring createResponse(bool success, const std::wstring& data = L"", const std::wstring& error = L"");
    std::wstring escapeJson(const std::wstring& input);
    
    std::vector<Skin> availableSkins_;
    std::vector<Config> configs_;
    std::vector<Skin> activeSkins_;
    std::map<std::wstring, std::vector<Skin>> categorizedSkins_;
    std::vector<std::wstring> categoryOrder_;
    std::vector<ReplaceableWeapon> replaceableWeapons_;
    std::map<std::wstring, std::wstring> stockSignatures_;
    
    bool autoInject_;
    bool autoRestore_;
    std::wstring gamePath_;
    
    MemoryManager mem_;

    std::mutex scanCacheMutex_;
    DWORD scanCachePid_ = 0;
    std::unordered_map<std::wstring, std::vector<uintptr_t>> scanCache_;
    std::unordered_map<std::wstring, uintptr_t> pickedAddrCache_;

    void initializeDefaultSkins();
    void loadConfigs();
    void saveConfigs();
    void loadSkins();
    void saveSkins();
    
    void loadSignatures();
    std::vector<unsigned char> parseSignature(const std::wstring& sigStr);
};
