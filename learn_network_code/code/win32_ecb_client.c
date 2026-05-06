#include "win32_ecb_client.h"

file_scope void
Win32ProcessPendingMessages()
{
  MSG Message;

  while(PeekMessageA(&Message, 0, 0, 0, PM_REMOVE))
  {
    switch(Message.message)
    {
      case WM_QUIT:
      {
        GlobalIsGameRunning = 0;
        break;
      }

      case WM_SYSKEYDOWN:
      case WM_SYSKEYUP:
      case WM_KEYDOWN:
      case WM_KEYUP:
      {
        u32 VKCode = (u32)Message.wParam;
        b32 IsKeyDownRepeat = (Message.lParam & (1 << 30)) != 0;
        b32 IsKeyDown = (Message.lParam & (1 << 31)) == 0;
        if(IsKeyDownRepeat != IsKeyDown)
        {
          if(VKCode == VK_ESCAPE)
          {
            GlobalIsGameRunning = 0;
          }
        }
        //@TODO(Emilio): Keyboard input exclusively here!
      } break;

      default:
      {
        TranslateMessage(&Message);
        DispatchMessageA(&Message);
      }
    }
  }
}



LRESULT CALLBACK
Win32MainWindowCallback(HWND Window, UINT Message,
           WPARAM WParam, LPARAM LParam)
{
  LRESULT Result = 0;

  switch(Message)
  {
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
    case WM_KEYDOWN:
    case WM_KEYUP:
    {
    } break;

    case WM_PAINT:
    {
      //@TODO(Emilio): Draw to the screen!
    } break;

    case WM_SIZE:
    {
    } break;

    case WM_ACTIVATEAPP:
    {
    } break;

    case WM_CLOSE:
    case WM_DESTROY:
    {
      GlobalIsGameRunning = 0;
    } break;

    default:
    {
      Result = DefWindowProc(Window, Message, WParam, LParam);
    }
  }

  return Result;
}

s32 WINAPI
wWinMain(HINSTANCE Instance, HINSTANCE PrevInstance,
         PWSTR CmdLine, s32 CmdShow)
{
  WNDCLASSA WindowClass = {};
  WindowClass.style = CS_HREDRAW|CS_VREDRAW;
  WindowClass.lpfnWndProc = &Win32MainWindowCallback;
  WindowClass.hInstance = Instance;
  WindowClass.lpszClassName = "ECBNetworkServerClass";

  if(RegisterClassA(&WindowClass))
  {
    HWND WindowHandle = CreateWindowExA(
      WS_EX_LAYERED,
      WindowClass.lpszClassName,
      "ECB Client App",
      WS_OVERLAPPEDWINDOW|WS_VISIBLE,
      CW_USEDEFAULT, CW_USEDEFAULT,
      CW_USEDEFAULT, CW_USEDEFAULT,
      0, 0, Instance, 0);
    if(WindowHandle)
    {

      //@NOTE(Emilio): Start of the game loop!
      GlobalIsGameRunning = 1;
      while(GlobalIsGameRunning)
      {
        Win32ProcessPendingMessages();
      }
    }
  }

}

