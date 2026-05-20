#include "SkinChangerBackend.h"

#include <windows.h>
#include <wrl.h>
#include <wil/com.h>
#include <WebView2.h>
#include <WebView2EnvironmentOptions.h>
#include <dwmapi.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>

#include <string>
#include <memory>
#include <sstream>
#include <cwctype>
#include <thread>
#include <filesystem>
#include <ctime>
 #include <string_view>
 #include <objbase.h>
 #include <fstream>
 #include <vector>
 #include <unordered_map>
 #include <mutex>

 #include "EmbeddedUI.h"

using namespace Microsoft::WRL;

static SkinChangerBackend* g_backend = nullptr;
static ComPtr<ICoreWebView2> g_webView;
static ComPtr<ICoreWebView2Controller> g_webViewController;
static HWND g_hwnd = nullptr;
static bool g_isFullscreen = false;
static RECT g_windowRect = {0};
static bool g_shownAfterFirstNav = false;

static std::filesystem::path GetExeDirectory()
{
    wchar_t path[MAX_PATH]{};
    const DWORD len = GetModuleFileNameW(nullptr, path, (DWORD)(sizeof(path) / sizeof(path[0])));
    if (len == 0 || len >= (DWORD)(sizeof(path) / sizeof(path[0]))) {
        return std::filesystem::current_path();
    }
    return std::filesystem::path(path).parent_path();
}

static void ShowMainWindowIfNeeded(HWND hwnd)
{
    if (!g_shownAfterFirstNav) {
        g_shownAfterFirstNav = true;
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);

        if (g_webViewController) {
            g_webViewController->put_IsVisible(TRUE);
            RECT bounds;
            GetClientRect(hwnd, &bounds);
            bounds.top = 0;
            g_webViewController->put_Bounds(bounds);
        }
    }
}

static void ApplyRoundedCorners(HWND hwnd)
{
    const DWM_WINDOW_CORNER_PREFERENCE pref = DWMWCP_ROUND;
    const HRESULT hr = DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
    if (FAILED(hr))
    {
        RECT rc{};
        if (GetClientRect(hwnd, &rc))
        {
            const int radius = 16;
            HRGN rgn = CreateRoundRectRgn(0, 0, rc.right + 1, rc.bottom + 1, radius, radius);
            SetWindowRgn(hwnd, rgn, TRUE);
        }
    }
}

static std::wstring EscapeForScript(const std::wstring& input)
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

static std::wstring BuildCommandResponseScript(const std::wstring& command, const std::wstring& payload)
{
    std::wstring escapedCommand = EscapeForScript(command);
    std::wstring safePayload = payload.empty() ? L"null" : payload;
    return L"window.onNativeMessage({\"command\":\"" + escapedCommand + L"\",\"data\":" + safePayload + L"});";
}


LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_TIMER:
        if (wParam == 1) {
            KillTimer(hwnd, 1);
            ShowMainWindowIfNeeded(hwnd);
        }
        if (wParam == 2) {
            KillTimer(hwnd, 2);
            if (!g_webViewController || !g_webView) {
                MessageBoxW(hwnd,
                    L"WebView2 failed to initialize in time.\n\nPlease reinstall Microsoft Edge WebView2 Runtime.",
                    L"WebView2 initialization error",
                    MB_ICONERROR | MB_OK);
                ShellExecuteW(hwnd, L"open", L"https://aka.ms/webview2", nullptr, nullptr, SW_SHOWNORMAL);
                PostQuitMessage(0);
            }
        }
        return 0;

    case WM_ERASEBKGND:
    {
        HDC hdc = (HDC)wParam;
        RECT rc;
        GetClientRect(hwnd, &rc);
        
        HBRUSH brBase = CreateSolidBrush(RGB(9, 9, 14));   
        
        FillRect(hdc, &rc, brBase);
        
        int height = rc.bottom - rc.top;
        for (int i = 0; i < height; i += 2) {
            RECT lineRect = rc;
            lineRect.top = rc.top + i;
            lineRect.bottom = lineRect.top + 2;
            
            float ratio = (float)i / height;
            int r, g, b;
            
            if (ratio < 0.5f) {
                float localRatio = ratio * 2.0f;
                r = 9 + (int)((15 - 9) * localRatio);
                g = 9 + (int)((15 - 9) * localRatio);
                b = 14 + (int)((22 - 14) * localRatio);
            } else {
                float localRatio = (ratio - 0.5f) * 2.0f;
                r = 15 - (int)((15 - 13) * localRatio);
                g = 15 - (int)((15 - 13) * localRatio);
                b = 22 - (int)((22 - 20) * localRatio);
            }
            
            HBRUSH lineBrush = CreateSolidBrush(RGB(r, g, b));
            FillRect(hdc, &lineRect, lineBrush);
            DeleteObject(lineBrush);
        }
        
        DeleteObject(brBase);
        return 1;
    }

    case WM_NCCALCSIZE:
        return 0;

    case WM_SIZE:
        if (g_webViewController)
        {
            RECT bounds;
            GetClientRect(hwnd, &bounds);
            bounds.top = 0;
            g_webViewController->put_Bounds(bounds);
        }
        if (!g_isFullscreen)
        {
            ApplyRoundedCorners(hwnd);
        }
        return 0;

    case WM_NCHITTEST:
    {
        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        ScreenToClient(hwnd, &pt);
        
        RECT rc;
        GetClientRect(hwnd, &rc);
        int border = 8;
        if (pt.y < border) {
            if (pt.x < border) return HTTOPLEFT;
            if (pt.x > rc.right - border) return HTTOPRIGHT;
            return HTTOP;
        }
        if (pt.y > rc.bottom - border) {
            if (pt.x < border) return HTBOTTOMLEFT;
            if (pt.x > rc.right - border) return HTBOTTOMRIGHT;
            return HTBOTTOM;
        }
        if (pt.x < border) return HTLEFT;
        if (pt.x > rc.right - border) return HTRIGHT;
        
        const int topbarHeight = 56;
        const int buttonsWidth = 84;
        if (pt.y < topbarHeight && pt.x < rc.right - buttonsWidth)
            return HTCAPTION;
        
        return HTCLIENT;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

void InitWebView(HWND hwnd)
{
    auto DirectoryExists = [](const std::wstring& path) -> bool {
        if (path.empty()) return false;
        DWORD attrs = GetFileAttributesW(path.c_str());
        return (attrs != INVALID_FILE_ATTRIBUTES) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0);
    };

    auto EnsureDirectory = [](const std::wstring& path) -> bool {
        if (path.empty()) return false;
        DWORD attrs = GetFileAttributesW(path.c_str());
        if (attrs != INVALID_FILE_ATTRIBUTES) {
            return (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
        }

        std::wstring current;
        current.reserve(path.size());
        for (size_t i = 0; i < path.size(); ++i) {
            const wchar_t ch = path[i];
            current.push_back(ch);
            if (ch == L'\\' || ch == L'/') {
                if (current.size() <= 3) continue;
                CreateDirectoryW(current.c_str(), nullptr);
            }
        }
        CreateDirectoryW(current.c_str(), nullptr);
        attrs = GetFileAttributesW(path.c_str());
        return (attrs != INVALID_FILE_ATTRIBUTES) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0);
    };

    auto GetWebView2UserDataDir = [&]() -> std::wstring {
        wil::unique_cotaskmem_string p;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &p)) && p) {
            std::wstring dir(p.get());
            dir += L"\\UtopiaChanger\\WebView2";
            EnsureDirectory(dir);
            return dir;
        }
        return std::wstring();
    };

    auto GetExeDir = []() -> std::wstring {
        wchar_t buf[MAX_PATH];
        DWORD n = GetModuleFileNameW(nullptr, buf, (DWORD)_countof(buf));
        if (n == 0 || n >= _countof(buf)) return std::wstring();
        std::wstring p(buf, n);
        size_t slash = p.find_last_of(L"\\/");
        if (slash == std::wstring::npos) return std::wstring();
        p.resize(slash);
        return p;
    };

    std::wstring exeDir = GetExeDir();
    std::wstring fixedRuntimeDir;
    if (!exeDir.empty()) {
        fixedRuntimeDir = exeDir + L"\\WebView2Runtime";
        if (!DirectoryExists(fixedRuntimeDir)) fixedRuntimeDir.clear();
    }

    PCWSTR browserExecutableFolder = fixedRuntimeDir.empty() ? nullptr : fixedRuntimeDir.c_str();

    LPWSTR versionInfo = nullptr;
    HRESULT vhr = GetAvailableCoreWebView2BrowserVersionString(browserExecutableFolder, &versionInfo);
    if (SUCCEEDED(vhr) && versionInfo) {
        CoTaskMemFree(versionInfo);
        versionInfo = nullptr;
    } else {
        if (versionInfo) CoTaskMemFree(versionInfo);
        
        if (!fixedRuntimeDir.empty()) {
            std::wstring webView2Exe = fixedRuntimeDir + L"\\msedgewebview2.exe";
            if (GetFileAttributesW(webView2Exe.c_str()) == INVALID_FILE_ATTRIBUTES) {
                fixedRuntimeDir.clear();
                browserExecutableFolder = nullptr;
            }
        }
        
        vhr = GetAvailableCoreWebView2BrowserVersionString(browserExecutableFolder, &versionInfo);
        if (SUCCEEDED(vhr) && versionInfo) {
            CoTaskMemFree(versionInfo);
            versionInfo = nullptr;
        } else {
            if (versionInfo) CoTaskMemFree(versionInfo);
            MessageBoxW(hwnd,
                L"Microsoft Edge WebView2 Runtime is not installed or is corrupted.\n\nPlease install Microsoft Edge WebView2 Runtime.",
                L"WebView2 Runtime missing",
                MB_ICONINFORMATION | MB_OK);

            ShellExecuteW(hwnd, L"open", L"https://aka.ms/webview2", nullptr, nullptr, SW_SHOWNORMAL);
            PostQuitMessage(0);
            return;
        }
    }

    const std::wstring userDataFolder = GetWebView2UserDataDir();
    PCWSTR userDataFolderPtr = userDataFolder.empty() ? nullptr : userDataFolder.c_str();

    CreateCoreWebView2EnvironmentWithOptions(
        browserExecutableFolder, userDataFolderPtr, nullptr,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [hwnd, fixedRuntimeDir](HRESULT result, ICoreWebView2Environment* env) -> HRESULT
            {
                if (FAILED(result)) {
                    if (fixedRuntimeDir.empty()) {
                        MessageBoxW(hwnd,
                            L"Failed to initialize WebView2.\n\nInstall Microsoft Edge WebView2 Runtime.",
                            L"WebView2 initialization error",
                            MB_ICONERROR | MB_OK);
                    } else {
                        MessageBoxW(hwnd,
                            L"Failed to initialize Fixed Version WebView2 Runtime.\n\nCheck WebView2Runtime folder.",
                            L"WebView2 initialization error",
                            MB_ICONERROR | MB_OK);
                    }
                    PostQuitMessage(0);
                    return result;
                }

                ComPtr<ICoreWebView2Environment> envKeepAlive = env;

                env->CreateCoreWebView2Controller(
                    hwnd,
                    Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                        [hwnd, envKeepAlive](HRESULT result, ICoreWebView2Controller* controller) -> HRESULT
                        {
                            if (FAILED(result)) {
                                MessageBoxW(hwnd,
                                    L"Failed to create WebView2 controller.",
                                    L"WebView2 error",
                                    MB_ICONERROR | MB_OK);
                                PostQuitMessage(0);
                                return result;
                            }

                            g_webViewController = controller;
                            g_webViewController->get_CoreWebView2(&g_webView);

                            if (g_webViewController) {
                                wil::com_ptr<ICoreWebView2Controller2> c2;
                                if (SUCCEEDED(g_webViewController->QueryInterface(IID_PPV_ARGS(&c2))) && c2) {
                                    COREWEBVIEW2_COLOR transparent{};
                                    transparent.A = 0;
                                    transparent.R = 0;
                                    transparent.G = 0;
                                    transparent.B = 0;
                                    c2->put_DefaultBackgroundColor(transparent);
                                }
                            }

                            auto CreateStreamFromBytes = [](const void* data, size_t size) -> ComPtr<IStream>
                            {
                                ComPtr<IStream> stream;
                                if (!data && size != 0) return stream;

                                HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, size);
                                if (!h) return stream;

                                void* dst = GlobalLock(h);
                                if (!dst) {
                                    GlobalFree(h);
                                    return stream;
                                }

                                memcpy(dst, data, size);
                                GlobalUnlock(h);

                                IStream* raw = nullptr;
                                if (SUCCEEDED(CreateStreamOnHGlobal(h, TRUE, &raw)) && raw) {
                                    stream.Attach(raw);
                                    return stream;
                                }

                                GlobalFree(h);
                                return stream;
                            };

                            auto HexVal = [](wchar_t c) -> int {
                                if (c >= L'0' && c <= L'9') return (int)(c - L'0');
                                if (c >= L'a' && c <= L'f') return (int)(c - L'a' + 10);
                                if (c >= L'A' && c <= L'F') return (int)(c - L'A' + 10);
                                return -1;
                            };

                            auto UrlDecodeUtf8Path = [&](const std::wstring& in) -> std::wstring {
                                std::string bytes;
                                bytes.reserve(in.size());

                                for (size_t i = 0; i < in.size(); ++i) {
                                    const wchar_t ch = in[i];
                                    if (ch == L'%' && i + 2 < in.size()) {
                                        int hi = HexVal(in[i + 1]);
                                        int lo = HexVal(in[i + 2]);
                                        if (hi >= 0 && lo >= 0) {
                                            bytes.push_back((char)((hi << 4) | lo));
                                            i += 2;
                                            continue;
                                        }
                                    }
                                    if (ch == L'+') {
                                        bytes.push_back(' ');
                                        continue;
                                    }
                                    bytes.push_back((char)(ch & 0xFF));
                                }

                                if (bytes.empty()) return std::wstring();
                                int wlen = MultiByteToWideChar(CP_UTF8, 0, bytes.data(), (int)bytes.size(), nullptr, 0);
                                if (wlen <= 0) {
                                    return in;
                                }
                                std::wstring out;
                                out.resize((size_t)wlen);
                                MultiByteToWideChar(CP_UTF8, 0, bytes.data(), (int)bytes.size(), out.data(), wlen);
                                return out;
                            };

                            auto StripQueryAndHash = [](std::wstring u) -> std::wstring {
                                size_t q = u.find(L'?');
                                if (q != std::wstring::npos) u.resize(q);
                                size_t h = u.find(L'#');
                                if (h != std::wstring::npos) u.resize(h);
                                return u;
                            };

                            auto CreateResponse = [envKeepAlive, CreateStreamFromBytes](ICoreWebView2WebResourceRequestedEventArgs* args, const void* data, size_t size, int status, const wchar_t* reason, const wchar_t* contentType) -> void
                            {
                                auto stream = CreateStreamFromBytes(data, size);
                                if (!stream) return;

                                std::wstring headers = L"Content-Type: ";
                                headers += contentType;
                                headers += L"\r\n";
                                headers += L"Cache-Control: public, max-age=31536000\r\n";

                                ComPtr<ICoreWebView2WebResourceResponse> resp;
                                if (envKeepAlive && SUCCEEDED(envKeepAlive->CreateWebResourceResponse(stream.Get(), status, reason, headers.c_str(), &resp)) && resp) {
                                    args->put_Response(resp.Get());
                                }
                            };

                            ComPtr<ICoreWebView2Settings> settings;
                            g_webView->get_Settings(&settings);
                            settings->put_IsScriptEnabled(TRUE);
                            settings->put_AreDefaultScriptDialogsEnabled(TRUE);
                            settings->put_IsWebMessageEnabled(TRUE);
                            settings->put_AreDevToolsEnabled(TRUE);

                            g_webView->AddWebResourceRequestedFilter(L"https://app/*", COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL);
                            EventRegistrationToken wrToken;
                            g_webView->add_WebResourceRequested(
                                Callback<ICoreWebView2WebResourceRequestedEventHandler>(
                                    [CreateResponse, StripQueryAndHash, UrlDecodeUtf8Path](_In_ ICoreWebView2* sender, _In_ ICoreWebView2WebResourceRequestedEventArgs* args) -> HRESULT
                                    {
                                        UNREFERENCED_PARAMETER(sender);

                                        static std::mutex s_fileCacheMutex;
                                        static std::unordered_map<std::wstring, std::vector<char>> s_fileCache;

                                        ComPtr<ICoreWebView2WebResourceRequest> req;
                                        args->get_Request(&req);
                                        if (!req) return S_OK;

                                        wil::unique_cotaskmem_string uri;
                                        req->get_Uri(&uri);
                                        if (!uri) return S_OK;

                                        const std::wstring u(uri.get());

                                        const std::wstring uNoQ = StripQueryAndHash(u);

                                        const std::wstring prefix = L"https://app/";
                                        if (uNoQ == L"https://app" || uNoQ == L"https://app/") {
                                            const std::string& b = GetEmbeddedIndexHtml();
                                            CreateResponse(args, b.data(), b.size(), 200, L"OK", L"text/html; charset=utf-8");
                                            return S_OK;
                                        }
                                        if (uNoQ.rfind(prefix, 0) != 0) return S_OK;

                                        const std::wstring relEnc = uNoQ.substr(prefix.size());
                                        const std::wstring rel = UrlDecodeUtf8Path(relEnc);

                                        auto serveFile = [&](std::wstring relative) -> bool
                                        {
                                            if (relative.find(L"..") != std::wstring::npos) {
                                                return false;
                                            }

                                            const std::filesystem::path relPath = std::filesystem::path(relative);
                                            const std::filesystem::path roots[2] = { GetExeDirectory(), std::filesystem::current_path() };

                                            std::filesystem::path p;
                                            for (const auto& r : roots) {
                                                const std::filesystem::path candidate = r / relPath;
                                                if (std::filesystem::exists(candidate) && std::filesystem::is_regular_file(candidate)) {
                                                    p = candidate;
                                                    break;
                                                }
                                            }

                                            if (p.empty()) {
                                                for (const auto& r : roots) {
                                                    const std::wstring missKey = (r / relPath).wstring();
                                                    std::lock_guard<std::mutex> lock(s_fileCacheMutex);
                                                    if (s_fileCache.find(missKey) == s_fileCache.end()) {
                                                        s_fileCache.emplace(missKey, std::vector<char>{});
                                                    }
                                                }
                                                return false;
                                            }

                                            const std::wstring cacheKey = p.wstring();

                                            {
                                                std::lock_guard<std::mutex> lock(s_fileCacheMutex);
                                                auto it = s_fileCache.find(cacheKey);
                                                if (it != s_fileCache.end()) {
                                                    const auto& data = it->second;
                                                    if (data.empty()) return false;
                                                    std::wstring ext = p.extension().wstring();
                                                    for (auto& c : ext) c = (wchar_t)towlower(c);

                                                    const wchar_t* ct = L"application/octet-stream";
                                                    if (ext == L".png") ct = L"image/png";
                                                    else if (ext == L".jpg" || ext == L".jpeg") ct = L"image/jpeg";
                                                    else if (ext == L".webp") ct = L"image/webp";
                                                    else if (ext == L".svg") ct = L"image/svg+xml";
                                                    else if (ext == L".ttf") ct = L"font/ttf";
                                                    else if (ext == L".otf") ct = L"font/otf";
                                                    else if (ext == L".woff") ct = L"font/woff";
                                                    else if (ext == L".woff2") ct = L"font/woff2";
                                                    else if (ext == L".css") ct = L"text/css; charset=utf-8";
                                                    else if (ext == L".js") ct = L"application/javascript; charset=utf-8";
                                                    else if (ext == L".html" || ext == L".htm") ct = L"text/html; charset=utf-8";

                                                    CreateResponse(args, data.data(), data.size(), 200, L"OK", ct);
                                                    return true;
                                                }
                                            }

                                            std::ifstream f(p, std::ios::binary);
                                            if (!f.is_open()) return false;
                                            std::vector<char> data((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
                                            f.close();

                                            {
                                                std::lock_guard<std::mutex> lock(s_fileCacheMutex);
                                                s_fileCache.emplace(cacheKey, data);
                                            }

                                            std::wstring ext = p.extension().wstring();
                                            for (auto& c : ext) c = (wchar_t)towlower(c);

                                            const wchar_t* ct = L"application/octet-stream";
                                            if (ext == L".png") ct = L"image/png";
                                            else if (ext == L".jpg" || ext == L".jpeg") ct = L"image/jpeg";
                                            else if (ext == L".webp") ct = L"image/webp";
                                            else if (ext == L".svg") ct = L"image/svg+xml";
                                            else if (ext == L".ttf") ct = L"font/ttf";
                                            else if (ext == L".otf") ct = L"font/otf";
                                            else if (ext == L".woff") ct = L"font/woff";
                                            else if (ext == L".woff2") ct = L"font/woff2";
                                            else if (ext == L".css") ct = L"text/css; charset=utf-8";
                                            else if (ext == L".js") ct = L"application/javascript; charset=utf-8";
                                            else if (ext == L".html" || ext == L".htm") ct = L"text/html; charset=utf-8";

                                            if (!data.empty()) CreateResponse(args, data.data(), data.size(), 200, L"OK", ct);
                                            else CreateResponse(args, "", 0, 200, L"OK", ct);
                                            return true;
                                        };

                                        if (relEnc.empty() || relEnc == L"index.html" || relEnc == L"index") {
                                            const std::string& b = GetEmbeddedIndexHtml();
                                            CreateResponse(args, b.data(), b.size(), 200, L"OK", L"text/html; charset=utf-8");
                                            return S_OK;
                                        }
                                        if (relEnc == L"styles.css") {
                                            const std::string& b = GetEmbeddedStylesCss();
                                            CreateResponse(args, b.data(), b.size(), 200, L"OK", L"text/css; charset=utf-8");
                                            return S_OK;
                                        }
                                        if (relEnc == L"script.js") {
                                            const std::string& b = GetEmbeddedScriptJs();
                                            CreateResponse(args, b.data(), b.size(), 200, L"OK", L"application/javascript; charset=utf-8");
                                            return S_OK;
                                        }

                                        if (serveFile(rel)) return S_OK;

                                        static const char kNotFound[] = "Not Found";
                                        CreateResponse(args, kNotFound, sizeof(kNotFound) - 1, 404, L"Not Found", L"text/plain; charset=utf-8");
                                        return S_OK;
                                    }).Get(),
                                &wrToken);

                            RECT bounds;
                            GetClientRect(hwnd, &bounds);
                            bounds.top = 0;
                            g_webViewController->put_Bounds(bounds);

                            EventRegistrationToken token;
                            g_webView->add_WebMessageReceived(
                                Callback<ICoreWebView2WebMessageReceivedEventHandler>(
                                    [](_In_ ICoreWebView2* sender, _In_ ICoreWebView2WebMessageReceivedEventArgs* args) -> HRESULT
                                    {
                                        UNREFERENCED_PARAMETER(sender);
                                        wil::unique_cotaskmem_string message;
                                        args->TryGetWebMessageAsString(&message);
                                        
                                        if (message)
                                        {
                                            std::wstring msg(message.get());
                                            
                                            if (msg.find(L"minimize") != std::wstring::npos)
                                            {
                                                ShowWindow(g_hwnd, SW_MINIMIZE);
                                                return S_OK;
                                            }
                                            else if (msg.find(L"fullscreen") != std::wstring::npos)
                                            {
                                                if (!g_isFullscreen)
                                                {
                                                    GetWindowRect(g_hwnd, &g_windowRect);
                                                    
                                                    MONITORINFO mi = { sizeof(mi) };
                                                    GetMonitorInfo(MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST), &mi);
                                                    
                                                    LONG_PTR style = GetWindowLongPtr(g_hwnd, GWL_STYLE);
                                                    SetWindowLongPtr(g_hwnd, GWL_STYLE, style & ~(WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU));
                                                    
                                                    SetWindowPos(g_hwnd, HWND_TOP,
                                                        mi.rcMonitor.left,
                                                        mi.rcMonitor.top,
                                                        mi.rcMonitor.right - mi.rcMonitor.left,
                                                        mi.rcMonitor.bottom - mi.rcMonitor.top,
                                                        SWP_FRAMECHANGED | SWP_NOZORDER);
                                                    
                                                    g_isFullscreen = true;
                                                }
                                                else
                                                {
                                                    LONG_PTR style = GetWindowLongPtr(g_hwnd, GWL_STYLE);
                                                    SetWindowLongPtr(g_hwnd, GWL_STYLE, style | WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU);
                                                    
                                                    SetWindowPos(g_hwnd, HWND_TOP,
                                                        g_windowRect.left,
                                                        g_windowRect.top,
                                                        g_windowRect.right - g_windowRect.left,
                                                        g_windowRect.bottom - g_windowRect.top,
                                                        SWP_FRAMECHANGED | SWP_NOZORDER);
                                                    
                                                    g_isFullscreen = false;
                                                }
                                                return S_OK;
                                            }
                                            else if (msg.find(L"close") != std::wstring::npos)
                                            {
                                                PostMessage(g_hwnd, WM_CLOSE, 0, 0);
                                                return S_OK;
                                            }
                                            else if (msg.find(L"drag") != std::wstring::npos)
                                            {
                                                ReleaseCapture();
                                                SendMessage(g_hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
                                                return S_OK;
                                            }
                                            
                                            if (g_backend)
                                            {
                                                std::wstring response;
                                                
                                                if (msg.find(L"{") == 0)
                                                {
                                                    response = g_backend->handleMessage(msg);
                                                }
                                                else
                                                {
                                                    response = g_backend->handleMessage(msg);
                                                }
                                                
                                                std::wstring script = BuildCommandResponseScript(msg, response);
                                                g_webView->ExecuteScript(script.c_str(), nullptr);
                                            }
                                        }
                                        
                                        return S_OK;
                                    }).Get(), &token);

                            EventRegistrationToken navToken{};
                            g_webView->add_NavigationCompleted(
                                Callback<ICoreWebView2NavigationCompletedEventHandler>(
                                    [hwnd](_In_ ICoreWebView2* sender, _In_ ICoreWebView2NavigationCompletedEventArgs* args) -> HRESULT
                                    {
                                        BOOL isSuccess = FALSE;
                                        COREWEBVIEW2_WEB_ERROR_STATUS status = COREWEBVIEW2_WEB_ERROR_STATUS_UNKNOWN;

                                        if (args) {
                                            args->get_IsSuccess(&isSuccess);
                                            args->get_WebErrorStatus(&status);
                                        }

                                        ShowMainWindowIfNeeded(hwnd);

                                        if (!isSuccess && sender) {
                                            std::wstringstream ss;
                                            ss << L"WebView2 navigation failed.\n\nWebErrorStatus: " << (int)status;
                                            MessageBoxW(hwnd, ss.str().c_str(), L"WebView2 navigation error", MB_ICONERROR | MB_OK);

                                            const wchar_t* html =
                                                LR"HTML(<!doctype html><html><head><meta charset='utf-8'>
<style>body{margin:0;font-family:Segoe UI,Arial;background:#09090e;color:#e9e9ef;display:flex;align-items:center;justify-content:center;height:100vh}
.box{max-width:680px;padding:24px;border:1px solid rgba(255,255,255,.12);border-radius:12px;background:rgba(255,255,255,.04)}
h1{margin:0 0 10px;font-size:18px}p{margin:6px 0;color:rgba(233,233,239,.72)}code{color:#fff}</style></head>
<body><div class='box'><h1>Failed to load UI</h1>
<p>WebView2 could not navigate to the embedded app.</p>
<p>Try reinstalling Microsoft Edge WebView2 Runtime.</p>
<p><a style='color:#ff4da6' href='https://aka.ms/webview2'>https://aka.ms/webview2</a></p>
</div></body></html>)HTML";
                                            sender->NavigateToString(html);
                                        }
                                        return S_OK;
                                    }).Get(),
                                &navToken);

                            SetTimer(hwnd, 1, 4000, nullptr);

                            SetTimer(hwnd, 2, 8000, nullptr);

                            std::wstring html;
                            {
                                const std::string& b = GetEmbeddedIndexHtml();
                                int wlen = MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)b.size(), nullptr, 0);
                                if (wlen > 0) {
                                    html.resize((size_t)wlen);
                                    MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)b.size(), html.data(), wlen);
                                }
                            }

                            const std::wstring baseTag = L"<base href=\"https://app/\">";
                            size_t headPos = html.find(L"<head>");
                            if (headPos != std::wstring::npos) {
                                headPos += 6;
                                html.insert(headPos, baseTag);
                            } else {
                                html.insert(0, baseTag);
                            }

                            g_webView->NavigateToString(html.c_str());
                            
                            return S_OK;
                        }).Get());
                
                return S_OK;
            }).Get());
}

int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PWSTR nCmdLine, _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(nCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    const HRESULT coInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(coInit)) {
        MessageBoxW(nullptr, L"Failed to initialize COM.", L"Error", MB_ICONERROR);
        return 1;
    }
    const wchar_t CLASS_NAME[] = L"UtopiaChangerWindow";
    
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(RGB(9, 9, 14));
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = (HICON)LoadImageW(hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, 0, 0, LR_DEFAULTSIZE);
    
    if (!RegisterClassW(&wc))
    {
        MessageBoxW(nullptr, L"Failed to register window class", L"Error", MB_ICONERROR);
        return 1;
    }
    
    g_hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Utopia Changer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1040, 680,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );
    
    if (!g_hwnd)
    {
        MessageBoxW(nullptr, L"Failed to create window", L"Error", MB_ICONERROR);
        return 1;
    }

    ApplyRoundedCorners(g_hwnd);
    
    g_backend = new SkinChangerBackend();

    ShowWindow(g_hwnd, SW_HIDE);
    
    InitWebView(g_hwnd);
    
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    if (g_backend)
    {
        g_backend = nullptr;
    }
    
    CoUninitialize();
    return 0;
}
