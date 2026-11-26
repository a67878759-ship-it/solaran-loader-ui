#include "main.h"

#include <tchar.h>
#include <dwmapi.h>
#include <string>
#include <Windows.h>

#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui_internal.h"
#include "font_defines.h"


char login[32]{};
char email[32]{};
char password[32]{};


static bool checkbox[10];
static bool remember_me;

class state_anim
{
private:

    inline static bool changing;
    inline static bool state_back;
    inline static int current_id;

public:

    inline static float alpha;

    int get_current_id()
    {
        return current_id;
    }

    void change_state()
    {
        changing = true;
    }

    void update_states()
    {
        if (changing) {
            alpha = ImLerp(alpha, state_back ? 1.f : 0.f, ImGui::GetIO().DeltaTime * 4.f);

            if (alpha < 0.05f)
            {
                current_id++;
                changing = false;
            }

        }
        else
            alpha = ImLerp(alpha, 1.f, ImGui::GetIO().DeltaTime * 4.f);
    }

};




int main(int, char**)
{
    WNDCLASSEXW wc;
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_CLASSDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = NULL;
    wc.cbWndExtra = NULL;
    wc.hInstance = nullptr;
    wc.hIcon = LoadIcon(0, IDI_APPLICATION);
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszMenuName = L"ImGui";
    wc.lpszClassName = L"Example";
    wc.hIconSm = LoadIcon(0, IDI_APPLICATION);


    RegisterClassExW(&wc);
    hwnd = CreateWindowExW(NULL, wc.lpszClassName, L"Loader", WS_POPUP, (GetSystemMetrics(SM_CXSCREEN) / 2) - (WIDTH / 2), (GetSystemMetrics(SM_CYSCREEN) / 2) - (HEIGHT / 2), WIDTH, HEIGHT, 0, 0, 0, 0);

    SetWindowLongA(hwnd, GWL_EXSTYLE, GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);
    SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 255, LWA_ALPHA);

    MARGINS margins = { -1 };
    DwmExtendFrameIntoClientArea(hwnd, &margins);

    POINT mouse;
    rc = { 0 };
    GetWindowRect(hwnd, &rc);

    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    SetWindowRgn(hwnd, CreateRoundRectRgn(0, 0, WIDTH, HEIGHT, 21, 21), FALSE);

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::ShowWindow(GetConsoleWindow(), SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    io.Fonts->AddFontFromMemoryTTF(&InterRegular, sizeof InterRegular, 19, NULL, io.Fonts->GetGlyphRangesCyrillic());

    static ImWchar icomoon_ranges[] = { 0x1, 0x10FFFD, 0 };

    static ImFontConfig icomoon_config;
    icomoon_config.OversampleH = icomoon_config.OversampleV = 1;
    icomoon_config.MergeMode = true;
    icomoon_config.GlyphOffset.y = 2.5f;

    io.Fonts->AddFontFromMemoryCompressedBase85TTF(icomoon_compressed_data_base85, 19.f, &icomoon_config, icomoon_ranges);



    medium_font = io.Fonts->AddFontFromMemoryTTF(&InterMedium, sizeof InterMedium, 18, NULL, io.Fonts->GetGlyphRangesCyrillic());

    icomoon_config.GlyphOffset.y = 0.f;

    io.Fonts->AddFontFromMemoryCompressedBase85TTF(icomoon_compressed_data_base85, 19.f, &icomoon_config, icomoon_ranges);


    bold_font = io.Fonts->AddFontFromMemoryTTF(&InterBold, sizeof InterBold, 38, NULL, io.Fonts->GetGlyphRangesCyrillic());

    bold_big_font = io.Fonts->AddFontFromMemoryTTF(&InterBold, sizeof InterBold, 23, NULL, io.Fonts->GetGlyphRangesCyrillic());

    small_font = io.Fonts->AddFontFromMemoryTTF(&InterRegular, sizeof InterRegular, 13, NULL, io.Fonts->GetGlyphRangesCyrillic());

    big_icon = io.Fonts->AddFontFromMemoryTTF(&icomoon, sizeof icomoon, 35, NULL, io.Fonts->GetGlyphRangesCyrillic());

    default_font = io.Fonts->AddFontFromMemoryTTF(&CinzelRegular, sizeof CinzelRegular, 19, NULL, io.Fonts->GetGlyphRangesCyrillic());

    icon_font = io.Fonts->AddFontFromMemoryTTF(&icomoon, sizeof icomoon, 25, NULL, io.Fonts->GetGlyphRangesCyrillic());

    medium_icon_font = io.Fonts->AddFontFromMemoryTTF(&icomoon, sizeof icomoon, 32, NULL, io.Fonts->GetGlyphRangesCyrillic());

    icon_small = io.Fonts->AddFontFromMemoryTTF(&icomoon, sizeof icomoon, 18, NULL, io.Fonts->GetGlyphRangesCyrillic());

    dot_font = io.Fonts->AddFontFromMemoryTTF(&icomoon, sizeof icomoon, 7, NULL, io.Fonts->GetGlyphRangesCyrillic());

    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    state_anim menu_anim;

    loading_by_lyapos loading_anim;
    c_theme_circle p_theme_circle;

    p_theme_circle.add(false);

    ImVec4 clear_color = ImVec4(0.1f, 0.1f, 0.1f, 0.f);

    ImGuiStyle& s = ImGui::GetStyle();

    s.FramePadding = ImVec2(5, 5);
    s.ItemSpacing = ImVec2(20, 20);
    s.WindowPadding = ImVec2(0, 0);
    s.FrameRounding = 6.f;
    s.WindowRounding = 19.f;
    s.WindowBorderSize = 0.f;
    s.PopupBorderSize = 0.f;
    s.WindowPadding = ImVec2(0, 0);
    s.ChildBorderSize = 10;

    bool done = false;
    while (!done)
    {
        MSG msg;
        while (::PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done)
            break;

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        {
            menu_anim.update_states();
            LoadImages();
            ImGui::SetNextWindowSize(ImVec2(WIDTH, HEIGHT));
            ImGui::Begin("General", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground);
            {
                UpdateTheme();

                auto draw = ImGui::GetWindowDrawList();
                const auto& p = ImGui::GetWindowPos();

                move_window();

                anim_speed = ImGui::GetIO().DeltaTime * 8.f;

                static int menu_state = 0;

                p_theme_circle.draw();

                draw->AddImageRounded(menu_bg, p, p + ImVec2(WIDTH, HEIGHT), ImVec2(0, 0), ImVec2(1, 1), ImColor(1.f, 1.f, 1.f, 0.9f), s.WindowRounding);

                ImGui::SetCursorPos(ImVec2(WIDTH - 120, 25.f));

                ImGui::PushFont(medium_font);

                ImGui::Text(bTheme ? ICON_MOON_LINE : ICON_SUN_LINE);
                if (ImGui::IsItemClicked())
                {
                    bTheme = !bTheme;
                    p_theme_circle.add(bTheme);
                }

                ImGui::SameLine();

                ImGui::Text(ICON_MINIMIZE_LINE);
                if (ImGui::IsItemClicked())
                {

                }

                ImGui::SameLine();

                ImGui::Text(ICON_CLOSE_LINE);
                if (ImGui::IsItemClicked())
                {
                    exit(0);
                }
                ImGui::PopFont();


                ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menu_anim.alpha);
                if (menu_anim.get_current_id() == 0) {

                    static int login_state = 0;
                    static float shake_offset = 0.0f;
                    static bool is_shaking = false;
                    static int shake_count = 0;
                    static float shake_timer = 0.0f;
                    static DWORD shake_start_time = 0;
                    static DWORD success_timer = 0;
                    static bool is_successful = false;

                    PushFont(bold_font);
                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "WELCOME BACK").x, p.y + 60.f), ImGui::GetColorU32(text_color[0].Value), "WELCOME BACK");
                    PopFont();

                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "Log in to c o n t i n u e").x, p.y + 104.f), ImGui::GetColorU32(text_color[0].Value), "^0Log in to ^1c o n t i n u e");

                    ImGui::SetCursorPos(ImVec2(100 + shake_offset, 170));
                    ImGui::BeginGroup();

                    ImGui::InputTextEx("Login", "c", login, 32, ImVec2(300, 50), 0);
                    ImGui::SetCursorPos(ImVec2(100 + shake_offset, 230));
                    ImGui::InputTextEx("Password", "c", password, 32, ImVec2(300, 50), 0);

                    ImGui::SetCursorPos(ImVec2(100, 295));
                    ImGui::Checkbox("Remember me", &remember_me);

                    ImGui::SetCursorPos(ImVec2(100, 335));
                    bool button_active = CalcTextSize(login).x > 1.f && CalcTextSize(password).x > 1.f;
                    if (ImGui::Button("Continue" ICON_RIGHT_LINE, ImVec2(300, 50), button_active)) {
                        login_state = 1;
                    }

                    if (login_state == 1) {
                        if (strcmp(login, "Lyapos") == 0) {
                            if (!is_successful) {
                                inputtext_color[0] = ImColor(75, 255, 75, 25);
                                inputtext_color[1] = ImColor(75, 255, 75, 255);
                                inputtext_color[2] = ImColor(75, 255, 75, 125);
                                inputtext_color[3] = ImColor(75, 255, 75, 25);
                                success_timer = GetTickCount();
                                is_successful = true;
                            }

                            if (GetTickCount() - success_timer >= 2000) {
                                menu_anim.change_state();
                                is_successful = false;
                                login_state = 0;
                            }
                        }
                        else {
                            if (!is_shaking) {
                                is_shaking = true;
                                shake_timer = 0.15f;
                                shake_count = 0;
                                shake_start_time = GetTickCount();
                            }
                        }
                    }

                    if (is_shaking) {
                        if (shake_count < 3) {
                            shake_timer -= ImGui::GetIO().DeltaTime;
                            if (shake_timer > 0.0f) {
                                float frequency = 50.0f;
                                float amplitude = 5.0f;
                                shake_offset = sinf(ImGui::GetTime() * frequency) * amplitude;
                                inputtext_color[0] = ImColor(255, 75, 75, 25);
                                inputtext_color[1] = ImColor(255, 75, 75, 255);
                                inputtext_color[2] = ImColor(255, 75, 75, 125);
                                inputtext_color[3] = ImColor(255, 75, 75, 25);
                            }
                            else {
                                shake_timer = 0.15f;
                                shake_count++;
                            }
                        }
                        else {
                            login_state = 0;
                            is_shaking = false;
                            shake_offset = 0.0f;
                            inputtext_color[0] = background_color;
                            inputtext_color[1] = text_color[0];
                            inputtext_color[2] = text_color[1];
                            inputtext_color[3] = stroke_color;
                        }
                    }
                    else if (!is_successful) {
                        shake_offset = ImLerp(shake_offset, 0.0f, ImGui::GetIO().DeltaTime * 12.f);
                        inputtext_color[0] = background_color;
                        inputtext_color[1] = text_color[0];
                        inputtext_color[2] = text_color[1];
                        inputtext_color[3] = stroke_color;
                    }

                    ImGui::EndGroup();

                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "Need some help? Contact our s u p p o r t").x, p.y + 440.f), ImGui::GetColorU32(text_color[0].Value), "^0Need some help? Contact our ^1s u p p o r t");

                    PushFont(small_font);
                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "solaran © copyright 2024").x, p.y + HEIGHT - 40), ImGui::GetColorU32(text_color[1].Value), "solaran © copyright 2024");
                    PopFont();
                }

                else if (menu_anim.get_current_id() == 1)
                {
                    PushFont(bold_font);
                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "LOADING").x, p.y + 50.f), ImGui::GetColorU32(text_color[0].Value), "LOADING");
                    PopFont();


                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "Please w a i t for a while").x, p.y + 94.f), text_color[0], "Please ^1w a i t^0 for a while"); // color change in imgui_draw.cpp in 4560 line

                    const char* loading_words[] = {
                        "Updating database...",
                        "Searching for files...",
                        "Optimizing performance...",
                        "Loading resources...",
                        "Establishing secure connection...",
                        "Initializing components...",
                        "Finalizing setup..."
                    };

                    static int current_text_id;
                    static float text_offset;
                    static bool text_changing = false;

                    static DWORD dwTickStart = GetTickCount();
                    if (GetTickCount() - dwTickStart > 1500)
                    {
                        text_changing = true;
                        dwTickStart = GetTickCount();
                    }

                    text_offset = ImLerp(text_offset, text_changing ? 70.f : 0.f, ImGui::GetIO().DeltaTime * 5.f);

                    if (text_offset > 45.f && text_changing)
                    {
                        if (current_text_id + 1 != IM_ARRAYSIZE(loading_words))
                            current_text_id++;
                        else
                            menu_anim.change_state();
                        text_changing = false;
                    }

                    draw->AddText(
                        ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), loading_words[current_text_id]).x, p.y + HEIGHT - 50 + text_offset),
                        text_color[1],
                        loading_words[current_text_id]
                    );

                    loading_anim.draw(); // Вызов анимации падения
                }
                else if (menu_anim.get_current_id() == 2)
                {

                    PushFont(bold_font);
                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "SOLARAN SPOOFER").x, p.y + 50.f), text_color[0], "SOLARAN SPOOFER");
                    PopFont();

                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "Go around and don't take any chances").x, p.y + 94.f), text_color[0], "Go around and ^1don't take ^0any chances"); // color change in imgui_draw.cpp in 4560 line

                    draw->AddText(ImVec2(center_text(p, p + ImVec2(WIDTH, HEIGHT), "Supported games: BattleEye, EAC, COD").x, p.y + 138.f), text_color[0], "Supported games: ^1BattleEye, EAC, COD");

                    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 10));
                    ImGui::SetCursorPos(ImVec2(60, 180));
                    ImGui::BeginChild("General functions", ImVec2(0, 265), 0, ImGuiWindowFlags_NoScrollbar);
                    {

                        Function("Spoof disk", ICON_AI_LINE, "Here you can leave any \ndescription for the function", &checkbox[1]);
                        ImGui::SameLine();
                        Function("Change ID", ICON_TRANSFORMATION_LINE, "Here you can leave any \ndescription for the function", &checkbox[2]);

                        Function("Clean logs", ICON_BROOM_LINE, "Here you can leave any \ndescription for the function", &checkbox[3]);
                        ImGui::SameLine();
                        Function("Spoof IPv4", ICON_COIN_2_LINE, "Here you can leave any \ndescription for the function", &checkbox[4]);

                        Function("Reparation", ICON_CELEBRATE_LINE, "Here you can leave any \ndescription for the function", &checkbox[5]);
                        ImGui::SameLine();
                        Function("HWID Spoof", ICON_BOMB_LINE, "Here you can leave any \ndescription for the function", &checkbox[6]);

                        Function("Function #1", ICON_SWORD_LINE, "Here you can leave any \ndescription for the function", &checkbox[7]);
                        ImGui::SameLine();
                        Function("Function #2", ICON_TIME_LINE, "Here you can leave any \ndescription for the function", &checkbox[8]);

                        ImGui::Dummy(ImVec2(ImGui::GetContentRegionAvail().x, 1));
                    }
                    ImGui::EndChild();

                    ImGui::SetCursorPos(ImVec2(60, 455));
                    ImGui::BeginGroup();
                    {
                        if (ImGui::LoadingButton("Run spoofer", ImVec2(180, 45), true))
                            is_success_loading = false;

                        ImGui::SameLine();
                        if (ImGui::LoadingButton("Continue", ImVec2(180, 45), true))
                            is_success_loading = true;

                    }
                    ImGui::EndGroup();

                    ImGui::PopStyleVar();


                    draw->AddRectFilled(p + ImVec2(50, 306), p + ImVec2(450, 308), ImColor(1.f, 1.f, 1.f, 0.03f), 360);
                }

            }

            ImGui::PopStyleVar();

            ImGui::End();
            RenderBlur(hwnd);
        }

        ImGui::Render();

        const float clear_color_with_alpha[4] = { 0 };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, NULL);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        g_pSwapChain->Present(1, 0);
    }

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}

bool CreateDeviceD3D(HWND hWnd)
{
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    if (D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext) != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = NULL; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = NULL; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = NULL; }
}

void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = NULL; }
}

// Forward declare message handler from imgui_impl_win32.cpp
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (g_pd3dDevice != NULL && wParam != SIZE_MINIMIZED)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, (UINT)LOWORD(lParam), (UINT)HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
            CreateRenderTarget();
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProc(hWnd, msg, wParam, lParam);
}
