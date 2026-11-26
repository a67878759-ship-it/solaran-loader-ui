#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <tchar.h>
#include "Fonts.h"

#include "image.h"
#include <d3d11.h>
#include <wincodec.h>
#pragma comment (lib, "windowscodecs.lib")

#include "imgui_settings.h"

static ID3D11Device* g_pd3dDevice = NULL;
static ID3D11DeviceContext* g_pd3dDeviceContext = NULL;
static IDXGISwapChain* g_pSwapChain = NULL;
static ID3D11RenderTargetView* g_mainRenderTargetView = NULL;

bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

HWND hwnd;
RECT rc;

float WIDTH = 500; // Loader Size X
float HEIGHT = 550; // Loader Size Y

ID3D11ShaderResourceView* bg = nullptr;

ID3D11ShaderResourceView* google_icon = nullptr;
ID3D11ShaderResourceView* twitter_icon = nullptr;

ID3D11ShaderResourceView* logo = nullptr;
ID3D11ShaderResourceView* menu_bg = nullptr;

ID3D11ShaderResourceView* gp = nullptr;

ID3D11ShaderResourceView* hd = nullptr;

static bool images_loaded = false;

ID3D11ShaderResourceView* Avatar = nullptr;

ID3D11ShaderResourceView* back_images[4];
ID3D11ShaderResourceView* product_images[4];

class loading_by_lyapos
{
private:

    float spacing = 95.f;
    float radius = 15.f;
    float fall_speed = 10.f;

    struct circle_info
    {
        float y_offset;
        bool is_back, achatado = false;
        ImVec2 size = ImVec2(0, 0);
        float shadow_width = 0;
    };

    std::vector<circle_info> circles;

public:

    loading_by_lyapos()
    {
        for (int i = 0; i < 3; i++)
        {
            float offsets[] = { 40.f, 26.666f, 13.333f };
            circles.push_back({ offsets[i], false, false, ImVec2(radius, radius) });
        }
    }

    void draw()
    {
        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;

        ImVec2 center = ImGui::GetCurrentWindow()->Rect().GetCenter();

        for (int i = 0; i < 3; i++)
        {
            float total_width = ((radius + spacing) * i) - spacing;

            const float max_y_offset = 60;
            const float delta_max_offset = 3.f;

            circles[i].y_offset = ImLerp(circles[i].y_offset, circles[i].is_back ? max_y_offset : 0.f, ImGui::GetIO().DeltaTime * fall_speed);

            circles[i].size.y = ImLerp(circles[i].size.y, circles[i].achatado ? radius / 2 : radius, ImGui::GetIO().DeltaTime * 16.f);
            circles[i].size.x = ImLerp(circles[i].size.x, circles[i].achatado ? radius + 4.f : radius, ImGui::GetIO().DeltaTime * 16.f);

            circles[i].shadow_width = ImLerp(circles[i].shadow_width, circles[i].is_back ? 3.f : circles[i].size.x / 2, ImGui::GetIO().DeltaTime * 10.f);


            if (circles[i].is_back && circles[i].y_offset > max_y_offset - delta_max_offset) {
                circles[i].is_back = false;
            }

            if (!circles[i].is_back && circles[i].y_offset < delta_max_offset)
                circles[i].is_back = true;

            if (circles[i].y_offset < 8.f)
                circles[i].achatado = true;
            else
                circles[i].achatado = false;

            //circles[i].achatado = ImGui::IsKeyDown(ImGuiKey_1);

            ImVec2 circle_center(center.x - total_width / 2, center.y - circles[i].y_offset);

            ImRect bb(circle_center - ImVec2(circles[i].size.x / 2, circles[i].size.y / 2), circle_center + ImVec2(circles[i].size.x / 2, circles[i].size.y / 2));

            ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(bb.GetCenter().x - circles[i].shadow_width, center.y), ImVec2(bb.GetCenter().x + circles[i].shadow_width, center.y + 4.f), ImColor(0.f, 0.f, 0.f, style.Alpha / 4), 150);
            ImGui::GetWindowDrawList()->AddShadowRect(ImVec2(bb.GetCenter().x - circles[i].shadow_width, center.y), ImVec2(bb.GetCenter().x + circles[i].shadow_width, center.y + 4.f), ImColor(0.f, 0.f, 0.f, style.Alpha), 25.f, ImVec2(0, 0), ImDrawFlags_RoundCornersAll, 150);

            ImGui::GetWindowDrawList()->AddShadowCircle(bb.GetCenter(), bb.GetSize().y / 2, ImGui::GetColorU32(main_color.Value), 35.f, ImVec2(0, 0), ImDrawFlags_RoundCornersAll, 150);
            ImGui::GetWindowDrawList()->AddRectFilled(bb.Min, bb.Max, ImGui::GetColorU32(main_color.Value), 360);


        }
    }

};
class c_theme_circle
{
private:

    ImColor dark_col = ImColor(17, 17, 19, 250);
    ImColor light_col = ImColor(225, 225, 225, 250);

    struct circle_info
    {
        float radius;
        ImColor color;
    };

    inline static std::vector<circle_info> circle;

public:

    void add(bool theme)
    {
        circle.push_back({ 0.f, !theme ? dark_col : light_col });
    }

    void draw()
    {
        for (int i = 0; i < circle.size(); i++)
        {
            circle[i].radius = ImLerp(circle[i].radius, 900.f, ImGui::GetIO().DeltaTime * 6.f);

            ImGui::GetWindowDrawList()->AddCircleFilled(ImGui::GetCurrentWindow()->Rect().GetTR(), circle[i].radius, circle[i].color, 360);
        }
    }

};

// --- Replacement for the deprecated D3DX11CreateShaderResourceViewFromMemory ---
// Decodes an in-memory image (PNG/JPG/BMP/...) with WIC and uploads it as a
// DXGI_FORMAT_R8G8B8A8_UNORM shader resource view.
static bool CreateSRVFromMemory(ID3D11Device* device, const void* data, size_t size, ID3D11ShaderResourceView** out_srv)
{
    if (!device || !data || size == 0 || !out_srv)
        return false;
    *out_srv = nullptr;

    static IWICImagingFactory* s_factory = nullptr;
    if (s_factory == nullptr)
    {
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&s_factory))))
            return false;
    }

    IWICStream* stream = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* converter = nullptr;
    unsigned char* pixels = nullptr;
    bool ok = false;

    if (SUCCEEDED(s_factory->CreateStream(&stream)) &&
        SUCCEEDED(stream->InitializeFromMemory(static_cast<BYTE*>(const_cast<void*>(data)), static_cast<DWORD>(size))) &&
        SUCCEEDED(s_factory->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) &&
        SUCCEEDED(s_factory->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(frame, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom)))
    {
        UINT width = 0, height = 0;
        if (SUCCEEDED(converter->GetSize(&width, &height)) && width > 0 && height > 0)
        {
            const UINT stride = width * 4;
            pixels = new unsigned char[stride * height];
            if (SUCCEEDED(converter->CopyPixels(nullptr, stride, stride * height, pixels)))
            {
                D3D11_TEXTURE2D_DESC desc = {};
                desc.Width = width;
                desc.Height = height;
                desc.MipLevels = 1;
                desc.ArraySize = 1;
                desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
                desc.SampleDesc.Count = 1;
                desc.Usage = D3D11_USAGE_DEFAULT;
                desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

                D3D11_SUBRESOURCE_DATA sub = {};
                sub.pSysMem = pixels;
                sub.SysMemPitch = stride;

                ID3D11Texture2D* texture = nullptr;
                if (SUCCEEDED(device->CreateTexture2D(&desc, &sub, &texture)) && texture != nullptr)
                {
                    D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc = {};
                    srv_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
                    srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                    srv_desc.Texture2D.MipLevels = 1;
                    ok = SUCCEEDED(device->CreateShaderResourceView(texture, &srv_desc, out_srv));
                    texture->Release();
                }
            }
        }
    }

    delete[] pixels;
    if (converter) converter->Release();
    if (frame)     frame->Release();
    if (decoder)   decoder->Release();
    if (stream)    stream->Release();
    return ok;
}

void LoadImages()
{
    if (images_loaded)
        return;

    // From Bytes
    CreateSRVFromMemory(g_pd3dDevice, logotype, sizeof(logotype), &logo);
    CreateSRVFromMemory(g_pd3dDevice, menu_background, sizeof(menu_background), &menu_bg);

    images_loaded = true;
}

void move_window() {

    GetWindowRect(hwnd, &rc);
    MoveWindow(hwnd, rc.left + ImGui::GetWindowPos().x, rc.top + ImGui::GetWindowPos().y, WIDTH, HEIGHT, TRUE);
    ImGui::SetWindowPos(ImVec2(0.f, 0.f));
}

void RenderBlur(HWND hwnd)
{
    struct ACCENTPOLICY
    {
        int na;
        int nf;
        int nc;
        int nA;
    };
    struct WINCOMPATTRDATA
    {
        int na;
        PVOID pd;
        ULONG ul;
    };

    const HINSTANCE hm = LoadLibrary(L"user32.dll");
    if (hm)
    {
        typedef BOOL(WINAPI* pSetWindowCompositionAttribute)(HWND, WINCOMPATTRDATA*);

        const pSetWindowCompositionAttribute SetWindowCompositionAttribute = (pSetWindowCompositionAttribute)GetProcAddress(hm, "SetWindowCompositionAttribute");
        if (SetWindowCompositionAttribute)
        {
            ACCENTPOLICY policy = { 3, 0, 0, 0 };

            WINCOMPATTRDATA data = { 19, &policy,sizeof(ACCENTPOLICY) };
            SetWindowCompositionAttribute(hwnd, &data);
        }
        FreeLibrary(hm);
    }
}
