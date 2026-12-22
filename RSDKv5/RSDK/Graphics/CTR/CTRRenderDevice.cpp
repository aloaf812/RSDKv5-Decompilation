#include <citro3d.h>
#include "vshader_shbin.h"
#define SCREEN_XSIZE_3DS (400)
#define SCREEN_YSIZE_3DS (240)

#define SCREEN_REFRESH (59.94f)

using namespace RSDK;

static float msPerFrame = 1000.0f / SCREEN_REFRESH;

u64 curFrame;
u64 prevFrame;
float msElapsed;

static C3D_RenderTarget* mainRT;

static DVLB_s* vshader_dvlb;
static shaderProgram_s program;
static int uLoc_projection;

#define DISPLAY_TRANSFER_FLAGS \
    (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | \
    GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB565) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB565) | \
    GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

bool RenderDevice::Init()
{
  gfxInitDefault();
  consoleInit(GFX_BOTTOM, NULL);

  if (printToConsole) {
    // dummy out later maybe possibly
    printf("RSDKv5 3DS: RenderDevice init\n");
    printf("The programmer has a nap. Hold out!\nProgrammer!\n");
  }

  gfxSetScreenFormat(GFX_TOP, GSP_RGB565_OES);
  gfxSetDoubleBuffering(GFX_TOP, true);

  C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
  mainRT = C3D_RenderTargetCreate(240, 400, GPU_RB_RGB565, -1);
  if (!mainRT) return false;
  C3D_RenderTargetSetOutput(mainRT, GFX_TOP, GFX_LEFT, DISPLAY_TRANSFER_FLAGS);
  
  scanlines = (ScanlineInfo*) malloc(SCREEN_YSIZE_3DS * sizeof(ScanlineInfo));
  if (!scanlines)
    return false;

  engine.inFocus = 1;
  videoSettings.windowState = WINDOWSTATE_ACTIVE;
  videoSettings.dimMax = 1.0;
  videoSettings.dimPercent = 1.0;

  vshader_dvlb = DVLB_ParseFile((u32*)vshader_shbin, vshader_shbin_size);
  shaderProgramInit(&program);
  C3D_BindProgram(&program);

  RSDK::SetScreenSize(0, SCREEN_XSIZE_3DS, SCREEN_YSIZE_3DS);

  memset(screens[0].frameBuffer, 0, SCREEN_XSIZE_3DS * SCREEN_YSIZE_3DS * sizeof(uint16));

  InitInputDevices();
  if (!AudioDevice::Init())
    return false;

  return true;
}

void RenderDevice::CopyFrameBuffer()
{
  return;
}

void RenderDevice::FlipScreen()
{
  // does this thing even work?
  C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
  // C3D_RenderTargetClear(mainRT, C3D_CLEAR_ALL, 0xFF0000FF, 0);
  C3D_FrameDrawOn(mainRT);
  C3D_FrameEnd(0);
}

void RenderDevice::Release(bool32 isRefresh)
{
  if (scanlines)
    free(scanlines);

  if (!isRefresh) {
    shaderProgramFree(&program);
    DVLB_Free(vshader_dvlb);
    
    C3D_RenderTargetDelete(mainRT);
    C3D_Fini();
    
    gfxExit();
  }
}

void RenderDevice::RefreshWindow()
{

}

void RenderDevice::SetupImageTexture(int32 width, int32 height, uint8* imagePixels)
{
  // TODO: implement
  return;
}

// TODO: you may have to rewrite parts of the engine elsewhere to hack 
// 3ds-theoraplayer in, just leave like this for now
void RenderDevice::SetupVideoTexture_YUV420(int32 width, int32 height, uint8* imagePixels)
{
  return;
}

void RenderDevice::SetupVideoTexture_YUV422(int32 width, int32 height, uint8* imagePixels)
{
  return;
}

void RenderDevice::SetupVideoTexture_YUV424(int32 width, int32 height, uint8* imagePixels)
{
  return;
}

bool RenderDevice::ProcessEvents()
{
  return true;
}

// TODO: re-use the frame limiter @JeffRuLz implemented with the CD port
void RenderDevice::InitFPSCap()
{
  return;
}

bool RenderDevice::CheckFPSCap()
{
  return true;
}

void RenderDevice::UpdateFPSCap()
{
  curFrame = osGetTime();
  msElapsed = (float) (curFrame - prevFrame);
  prevFrame = curFrame;
}

bool RenderDevice::CheckForFrameSkip() 
{
  if (msElapsed <= ceil(msPerFrame * 2.0))
    return false;
  else
    return true;    
}

// NOTE: shaders likely won't ever be supported by the 3DS port; given
// that the Retro Engine's internal resolution matches that of the 3DS's 
// screen, they probably wouldn't look too great if implemented anyways
void RenderDevice::LoadShader(const char* fileName, bool32 linear)
{
  return;
}

bool RenderDevice::InitShaders()
{
  return true;
}

bool RenderDevice::SetupRendering()
{
  // is anything even really needed here?
  return true;
}

void RenderDevice::InitVertexBuffer()
{
  // TODO: is this needed, since the buffer is copied to the screen in SW?
  return;
}

bool RenderDevice::InitGraphicsAPI()
{
  // TODO: implement, if needed 
  return true;
}

void RenderDevice::GetDisplays()
{
  // TODO: implement, if needed
  return;
}

void RenderDevice::GetWindowSize(int32* width, int32* height) {
  if (width)
    *width = 400;

  if (height)
    *height = 240;
}
