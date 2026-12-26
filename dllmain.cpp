#include <cstdint>
#include <vector>
#include <windows.h>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

// ---------------------------------------------------------
// 1. version.dll Proxy Exports (All 17 Windows x64 Exports)
// ---------------------------------------------------------
#pragma comment(linker, "/export:GetFileVersionInfoA=Proxy_GetFileVersionInfoA")
#pragma comment(                                                               \
    linker,                                                                    \
    "/export:GetFileVersionInfoByHandle=Proxy_GetFileVersionInfoByHandle")
#pragma comment(linker,                                                        \
                "/export:GetFileVersionInfoExA=Proxy_GetFileVersionInfoExA")
#pragma comment(linker,                                                        \
                "/export:GetFileVersionInfoExW=Proxy_GetFileVersionInfoExW")
#pragma comment(                                                               \
    linker, "/export:GetFileVersionInfoSizeA=Proxy_GetFileVersionInfoSizeA")
#pragma comment(                                                               \
    linker,                                                                    \
    "/export:GetFileVersionInfoSizeExA=Proxy_GetFileVersionInfoSizeExA")
#pragma comment(                                                               \
    linker,                                                                    \
    "/export:GetFileVersionInfoSizeExW=Proxy_GetFileVersionInfoSizeExW")
#pragma comment(                                                               \
    linker, "/export:GetFileVersionInfoSizeW=Proxy_GetFileVersionInfoSizeW")
#pragma comment(linker, "/export:GetFileVersionInfoW=Proxy_GetFileVersionInfoW")
#pragma comment(linker, "/export:VerFindFileA=Proxy_VerFindFileA")
#pragma comment(linker, "/export:VerFindFileW=Proxy_VerFindFileW")
#pragma comment(linker, "/export:VerInstallFileA=Proxy_VerInstallFileA")
#pragma comment(linker, "/export:VerInstallFileW=Proxy_VerInstallFileW")
#pragma comment(linker, "/export:VerLanguageNameA=Proxy_VerLanguageNameA")
#pragma comment(linker, "/export:VerLanguageNameW=Proxy_VerLanguageNameW")
#pragma comment(linker, "/export:VerQueryValueA=Proxy_VerQueryValueA")
#pragma comment(linker, "/export:VerQueryValueW=Proxy_VerQueryValueW")

static HMODULE g_OrigVersionDll = nullptr;
static FARPROC g_OrigFuncs[17] = {nullptr};

static const char *kExportNames[17] = {"GetFileVersionInfoA",
                                       "GetFileVersionInfoByHandle",
                                       "GetFileVersionInfoExA",
                                       "GetFileVersionInfoExW",
                                       "GetFileVersionInfoSizeA",
                                       "GetFileVersionInfoSizeExA",
                                       "GetFileVersionInfoSizeExW",
                                       "GetFileVersionInfoSizeW",
                                       "GetFileVersionInfoW",
                                       "VerFindFileA",
                                       "VerFindFileW",
                                       "VerInstallFileA",
                                       "VerInstallFileW",
                                       "VerLanguageNameA",
                                       "VerLanguageNameW",
                                       "VerQueryValueA",
                                       "VerQueryValueW"};

void InitVersionProxy() {
  if (g_OrigVersionDll)
    return;
  char sysPath[MAX_PATH]{};
  GetSystemDirectoryA(sysPath, MAX_PATH);
  strcat_s(sysPath, "\\version.dll");
  g_OrigVersionDll = LoadLibraryA(sysPath);
  if (!g_OrigVersionDll)
    return;

  for (int i = 0; i < 17; ++i) {
    g_OrigFuncs[i] = GetProcAddress(g_OrigVersionDll, kExportNames[i]);
  }
}

extern "C" {
BOOL WINAPI Proxy_GetFileVersionInfoA(LPCSTR a, DWORD b, DWORD c, LPVOID d) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoA)>(g_OrigFuncs[0])(
      a, b, c, d);
}
int WINAPI Proxy_GetFileVersionInfoByHandle(int a, HANDLE b, LPVOID *c,
                                            PUINT d) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoByHandle)>(
      g_OrigFuncs[1])(a, b, c, d);
}
BOOL WINAPI Proxy_GetFileVersionInfoExA(DWORD a, LPCSTR b, DWORD c, DWORD d,
                                        LPVOID e) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoExA)>(
      g_OrigFuncs[2])(a, b, c, d, e);
}
BOOL WINAPI Proxy_GetFileVersionInfoExW(DWORD a, LPCWSTR b, DWORD c, DWORD d,
                                        LPVOID e) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoExW)>(
      g_OrigFuncs[3])(a, b, c, d, e);
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeA(LPCSTR a, LPDWORD b) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoSizeA)>(
      g_OrigFuncs[4])(a, b);
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeExA(DWORD a, LPCSTR b, LPDWORD c) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoSizeExA)>(
      g_OrigFuncs[5])(a, b, c);
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeExW(DWORD a, LPCWSTR b, LPDWORD c) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoSizeExW)>(
      g_OrigFuncs[6])(a, b, c);
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeW(LPCWSTR a, LPDWORD b) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoSizeW)>(
      g_OrigFuncs[7])(a, b);
}
BOOL WINAPI Proxy_GetFileVersionInfoW(LPCWSTR a, DWORD b, DWORD c, LPVOID d) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_GetFileVersionInfoW)>(g_OrigFuncs[8])(
      a, b, c, d);
}
DWORD WINAPI Proxy_VerFindFileA(DWORD a, LPCSTR b, LPCSTR c, LPCSTR d, LPSTR e,
                                PUINT f, LPSTR g, PUINT h) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerFindFileA)>(g_OrigFuncs[9])(
      a, b, c, d, e, f, g, h);
}
DWORD WINAPI Proxy_VerFindFileW(DWORD a, LPCWSTR b, LPCWSTR c, LPCWSTR d,
                                LPWSTR e, PUINT f, LPWSTR g, PUINT h) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerFindFileW)>(g_OrigFuncs[10])(
      a, b, c, d, e, f, g, h);
}
DWORD WINAPI Proxy_VerInstallFileA(DWORD a, LPCSTR b, LPCSTR c, LPCSTR d,
                                   LPCSTR e, LPCSTR f, LPSTR g, PUINT h) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerInstallFileA)>(g_OrigFuncs[11])(
      a, b, c, d, e, f, g, h);
}
DWORD WINAPI Proxy_VerInstallFileW(DWORD a, LPCWSTR b, LPCWSTR c, LPCWSTR d,
                                   LPCWSTR e, LPCWSTR f, LPWSTR g, PUINT h) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerInstallFileW)>(g_OrigFuncs[12])(
      a, b, c, d, e, f, g, h);
}
DWORD WINAPI Proxy_VerLanguageNameA(DWORD a, LPSTR b, DWORD c) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerLanguageNameA)>(g_OrigFuncs[13])(
      a, b, c);
}
DWORD WINAPI Proxy_VerLanguageNameW(DWORD a, LPWSTR b, DWORD c) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerLanguageNameW)>(g_OrigFuncs[14])(
      a, b, c);
}
BOOL WINAPI Proxy_VerQueryValueA(LPCVOID a, LPCSTR b, LPVOID *c, PUINT d) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerQueryValueA)>(g_OrigFuncs[15])(
      a, b, c, d);
}
BOOL WINAPI Proxy_VerQueryValueW(LPCVOID a, LPCWSTR b, LPVOID *c, PUINT d) {
  InitVersionProxy();
  return reinterpret_cast<decltype(&Proxy_VerQueryValueW)>(g_OrigFuncs[16])(
      a, b, c, d);
}
}

// ---------------------------------------------------------
// 2. Top-Left "GOD MODE" & "1-HIT KILL" Status Banner
// ---------------------------------------------------------
bool g_GodMode = true;
bool g_OneHitKill = true;
HWND g_BannerHwnd = nullptr;
HWND g_GameHwnd = nullptr;
HFONT g_BannerFont = nullptr;

HWND FindGameWindow() {
  HWND hwnd = nullptr;
  DWORD pid = GetCurrentProcessId();
  while ((hwnd = FindWindowExA(nullptr, hwnd, nullptr, nullptr)) != nullptr) {
    DWORD wPid = 0;
    GetWindowThreadProcessId(hwnd, &wPid);
    if (wPid == pid && IsWindowVisible(hwnd) && hwnd != g_BannerHwnd) {
      RECT rc{};
      GetClientRect(hwnd, &rc);
      if (rc.right > 300 && rc.bottom > 200)
        return hwnd;
    }
  }
  return nullptr;
}

LRESULT CALLBACK BannerWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                               LPARAM lParam) {
  if (msg == WM_PAINT) {
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT rc{};
    GetClientRect(hwnd, &rc);

    HBRUSH keyBrush = CreateSolidBrush(RGB(1, 1, 1));
    FillRect(hdc, &rc, keyBrush);
    DeleteObject(keyBrush);

    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ oldFont = SelectObject(hdc, g_BannerFont);

    auto drawLine = [&](int yTop, const char *text, bool active) {
      RECT shadowRc = {rc.left + 2, yTop + 2, rc.right, yTop + 26};
      SetTextColor(hdc, RGB(10, 10, 10));
      DrawTextA(hdc, text, -1, &shadowRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

      RECT textRc = {rc.left, yTop, rc.right, yTop + 24};
      SetTextColor(hdc, active ? RGB(0, 255, 85) : RGB(255, 70, 70));
      DrawTextA(hdc, text, -1, &textRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    };

    drawLine(0, g_GodMode ? "GOD MODE: ON" : "GOD MODE: OFF", g_GodMode);
    drawLine(24, g_OneHitKill ? "1-HIT KILL: ON" : "1-HIT KILL: OFF",
             g_OneHitKill);

    SelectObject(hdc, oldFont);
    EndPaint(hwnd, &ps);
    return 0;
  }
  return DefWindowProcA(hwnd, msg, wParam, lParam);
}

DWORD WINAPI BannerThread(LPVOID) {
  WNDCLASSEXA wc{};
  wc.cbSize = sizeof(wc);
  wc.lpfnWndProc = BannerWndProc;
  wc.hInstance = GetModuleHandleA(nullptr);
  wc.lpszClassName = "NG2B_GreenBanner";
  RegisterClassExA(&wc);

  g_BannerFont =
      CreateFontA(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, FALSE,
                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                  NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

  g_BannerHwnd =
      CreateWindowExA(WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                          WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                      wc.lpszClassName, "", WS_POPUP, 20, 20, 230, 52, nullptr,
                      nullptr, wc.hInstance, nullptr);

  SetLayeredWindowAttributes(g_BannerHwnd, RGB(1, 1, 1), 0, LWA_COLORKEY);
  ShowWindow(g_BannerHwnd, SW_SHOWNA);
  SetTimer(g_BannerHwnd, 1, 100, nullptr);

  MSG msg{};
  while (GetMessageA(&msg, nullptr, 0, 0)) {
    if (msg.message == WM_TIMER) {
      if (!g_GameHwnd || !IsWindow(g_GameHwnd)) {
        g_GameHwnd = FindGameWindow();
      }
      if (g_GameHwnd) {
        HWND fg = GetForegroundWindow();
        if (fg == g_GameHwnd || fg == g_BannerHwnd) {
          POINT pt{0, 0};
          ClientToScreen(g_GameHwnd, &pt);
          SetWindowPos(g_BannerHwnd, HWND_TOPMOST, pt.x + 16, pt.y + 14, 230,
                       52, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        } else {
          ShowWindow(g_BannerHwnd, SW_HIDE);
        }
      }
    }
    TranslateMessage(&msg);
    DispatchMessageA(&msg);
  }
  return 0;
}

// ---------------------------------------------------------
// 3. NINJA GAIDEN 2 Black v1.0.7.0 Pure ASM God Mode + 1-Hit Kill
// ---------------------------------------------------------
uintptr_t g_ModBase = 0;
volatile uintptr_t g_PlayerRsi = 0;
uint16_t g_PlayerMaxHp = 0;

std::vector<uintptr_t> FindAllPatterns(HMODULE hMod,
                                       const std::vector<int> &pattern) {
  std::vector<uintptr_t> matches;
  if (!hMod)
    return matches;

  uint8_t *base = reinterpret_cast<uint8_t *>(hMod);
  auto *dosHeader = reinterpret_cast<PIMAGE_DOS_HEADER>(base);
  if (dosHeader->e_magic != IMAGE_DOS_SIGNATURE)
    return matches;

  auto *ntHeaders =
      reinterpret_cast<PIMAGE_NT_HEADERS>(base + dosHeader->e_lfanew);
  if (ntHeaders->Signature != IMAGE_NT_SIGNATURE)
    return matches;

  size_t size = ntHeaders->OptionalHeader.SizeOfImage;
  size_t patLen = pattern.size();
  const int *patData = pattern.data();

  for (size_t i = 0; i <= size - patLen; ++i) {
    bool found = true;
    for (size_t j = 0; j < patLen; ++j) {
      int val = *(patData + j);
      if (val != -1 && *(base + i + j) != static_cast<uint8_t>(val)) {
        found = false;
        break;
      }
    }
    if (found)
      matches.push_back(reinterpret_cast<uintptr_t>(base + i));
  }
  return matches;
}

void *AllocNear(uintptr_t target, size_t size) {
  SYSTEM_INFO sysInfo{};
  GetSystemInfo(&sysInfo);
  uintptr_t gran = sysInfo.dwAllocationGranularity;
  uintptr_t start =
      (target > 0x70000000) ? (target - 0x70000000) & ~(gran - 1) : gran;

  for (uintptr_t addr = start; addr < target + 0x70000000; addr += gran) {
    void *p = VirtualAlloc(reinterpret_cast<void *>(addr), size,
                           MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (p)
      return p;
  }
  return nullptr;
}

void InstallCombatHook(uintptr_t hookAddr, uint8_t b0, uint8_t b1, uint8_t b2) {
  uintptr_t returnAddr = hookAddr + 9;
  void *codeCave = AllocNear(hookAddr, 256);
  if (!codeCave)
    return;

  uint8_t *cave = static_cast<uint8_t *>(codeCave);
  uintptr_t godFlagAddr = reinterpret_cast<uintptr_t>(&g_GodMode);
  uintptr_t ohkFlagAddr = reinterpret_cast<uintptr_t>(&g_OneHitKill);
  uintptr_t playerRsiAddr = reinterpret_cast<uintptr_t>(&g_PlayerRsi);

  std::vector<uint8_t> stub;
  auto emit = [&](std::initializer_list<uint8_t> bytes) {
    stub.insert(stub.end(), bytes);
  };
  auto emitU64 = [&](uint64_t val) {
    size_t pos = stub.size();
    stub.resize(pos + 8);
    *reinterpret_cast<uint64_t *>(stub.data() + pos) = val;
  };

  // 1. If R14 != 0 -> enemy_hit
  emit({0x4D, 0x85, 0xF6});
  emit({0x75, 0x00});
  size_t jnzEnemyPos = stub.size() - 1;

  // 2. Compare RSI directly against exact Player struct pointer [g_PlayerRsi]
  emit({0x50}); // push rax
  emit({0x48, 0xB8});
  emitU64(playerRsiAddr);
  emit({0x48, 0x3B, 0x30}); // cmp rsi, [rax]
  emit({0x75, 0x00});       // jne enemy_hit_pop (NOT Ryu -> treat as enemy!)
  size_t jneEnemyPopPos = stub.size() - 1;

  // 3. Player hit (RSI == g_PlayerRsi): check g_GodMode == 1
  emit({0x48, 0xB8});
  emitU64(godFlagAddr);
  emit({0x80, 0x38, 0x01}); // cmp byte ptr [rax], 1
  emit({0x75, 0x00});       // jne restore_rax
  size_t jneRestorePos = stub.size() - 1;

  // God Mode ON -> pop rax; xor eax, eax; jmp apply_damage
  emit({0x58, 0x31, 0xC0});
  emit({0xEB, 0x00});
  size_t jmpApplyFromPlayerPos = stub.size() - 1;

  // enemy_hit_pop: pop rax first
  size_t enemyPopLabel = stub.size();
  emit({0x58});

  // enemy_hit: check g_OneHitKill == 1
  size_t enemyHitLabel = stub.size();
  emit({0x50}); // push rax
  emit({0x48, 0xB8});
  emitU64(ohkFlagAddr);
  emit({0x80, 0x38, 0x01}); // cmp byte ptr [rax], 1
  emit({0x58});             // pop rax
  emit({0x75, 0x00});
  size_t jneApplyFromEnemyPos = stub.size() - 1;

  // One-Hit Kill ON -> mov eax, 0xFFFF (instant lethal damage to enemy!)
  emit({0xB8, 0xFF, 0xFF, 0x00, 0x00});
  emit({0xEB, 0x00});
  size_t jmpApplyFromOhkPos = stub.size() - 1;

  // restore_rax: pop rax
  size_t restoreRaxLabel = stub.size();
  emit({0x58});

  // apply_damage (original 9 bytes):
  size_t applyDamageLabel = stub.size();
  emit({b0, b1, b2, 0x41, 0xBF, 0xFF, 0xFF, 0x00, 0x00});

  // jmp qword ptr [rip] -> returnAddr
  emit({0xFF, 0x25, 0x00, 0x00, 0x00, 0x00});
  emitU64(returnAddr);

  // Patch exact relative offsets:
  *(stub.data() + jnzEnemyPos) =
      static_cast<uint8_t>(enemyHitLabel - (jnzEnemyPos + 1));
  *(stub.data() + jneEnemyPopPos) =
      static_cast<uint8_t>(enemyPopLabel - (jneEnemyPopPos + 1));
  *(stub.data() + jneRestorePos) =
      static_cast<uint8_t>(restoreRaxLabel - (jneRestorePos + 1));
  *(stub.data() + jmpApplyFromPlayerPos) =
      static_cast<uint8_t>(applyDamageLabel - (jmpApplyFromPlayerPos + 1));
  *(stub.data() + jneApplyFromEnemyPos) =
      static_cast<uint8_t>(applyDamageLabel - (jneApplyFromEnemyPos + 1));
  *(stub.data() + jmpApplyFromOhkPos) =
      static_cast<uint8_t>(applyDamageLabel - (jmpApplyFromOhkPos + 1));

  memcpy(cave, stub.data(), stub.size());

  DWORD oldProtect = 0;
  VirtualProtect(reinterpret_cast<void *>(hookAddr), 9, PAGE_EXECUTE_READWRITE,
                 &oldProtect);

  int32_t relOffset = static_cast<int32_t>(
      reinterpret_cast<uintptr_t>(codeCave) - (hookAddr + 5));
  std::vector<uint8_t> patch = {0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90};
  *reinterpret_cast<int32_t *>(patch.data() + 1) = relOffset;
  memcpy(reinterpret_cast<void *>(hookAddr), patch.data(), 9);

  VirtualProtect(reinterpret_cast<void *>(hookAddr), 9, oldProtect,
                 &oldProtect);
}

DWORD WINAPI ModThread(LPVOID) {

  CreateThread(nullptr, 0, BannerThread, nullptr, 0, nullptr);
  HMODULE hGameModule = nullptr;
  while ((hGameModule = GetModuleHandleA("gamemodule.dll")) == nullptr) {
    Sleep(250);
  }
  g_ModBase = reinterpret_cast<uintptr_t>(hGameModule);
  g_PlayerRsi = g_ModBase + 0x33772F0;
  Sleep(1500);
  for (uintptr_t addr :
       FindAllPatterns(hGameModule, {0x66, 0x2B, 0xD0, 0x41, 0xBF, 0xFF, 0xFF,
                                     0x00, 0x00})) {
    InstallCombatHook(addr, 0x66, 0x2B, 0xD0);
  }
  for (uintptr_t addr :
       FindAllPatterns(hGameModule, {0x66, 0x29, 0xC2, 0x41, 0xBF, 0xFF, 0xFF,
                                     0x00, 0x00})) {
    InstallCombatHook(addr, 0x66, 0x29, 0xC2);
  }
  int tickCounter = 0;
  while (true) {
    uintptr_t rsi = g_PlayerRsi;
    if (rsi != 0) {
      uint16_t *pCurHp = reinterpret_cast<uint16_t *>(rsi + 0x9AD8);
      uint16_t curHp = *pCurHp;
      if (curHp >= 500 && curHp <= 4000 && curHp > g_PlayerMaxHp) {
        g_PlayerMaxHp = curHp;
      }
      if (g_GodMode && g_PlayerMaxHp > 0 && curHp < g_PlayerMaxHp) {
        *pCurHp = g_PlayerMaxHp;
      }
    }
    if (++tickCounter >= 25) {
      tickCounter = 0;
      if ((GetAsyncKeyState(VK_F1) & 1) || (GetAsyncKeyState(VK_NUMPAD1) & 1)) {
        g_GodMode = !g_GodMode;
        if (!g_GodMode)
          g_PlayerMaxHp = 0;
        Beep(g_GodMode ? 850 : 400, 120);
        if (g_BannerHwnd)
          InvalidateRect(g_BannerHwnd, nullptr, TRUE);
      }
      if ((GetAsyncKeyState(VK_F2) & 1) || (GetAsyncKeyState(VK_NUMPAD2) & 1)) {
        g_OneHitKill = !g_OneHitKill;
        Beep(g_OneHitKill ? 1050 : 500, 120);
        if (g_BannerHwnd)
          InvalidateRect(g_BannerHwnd, nullptr, TRUE);
      }
    }
    Sleep(1);
  }
  return 0;
}
BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(hModule);
    InitVersionProxy();
    CreateThread(nullptr, 0, ModThread, nullptr, 0, nullptr);
  } else if (reason == DLL_PROCESS_DETACH) {
    if (g_OrigVersionDll) {
      FreeLibrary(g_OrigVersionDll);
    }
  }
  return TRUE;
}