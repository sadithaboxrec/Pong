#include <windows.h>


bool running = true;

void* buffer_memory;
int buffer_width;
int buffer_height;

BITMAPINFO buffer_bitmap_info;

LRESULT CALLBACK window_callback(HWND hwnd , UINT uMsg , WPARAM wParam, LPARAM lParam ) {

	LRESULT result = 0;

	switch (uMsg) {

	case WM_CLOSE:

	case WM_DESTROY: {
		running = false;
	} break;

				   // IF THE WINDOW CHANGED IT SIZE
	case WM_SIZE: {

		RECT rect;
		GetClientRect(hwnd, &rect);
		buffer_width = rect.right - rect.left;
		buffer_height  = rect.bottom - rect.top;

		int buffer_size = buffer_width * buffer_height * sizeof(unsigned int);

		if (buffer_memory) VirtualFree(buffer_memory, 0, MEM_RELEASE);
		buffer_memory = VirtualAlloc(0, buffer_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

		buffer_bitmap_info.bmiHeader.biSize = sizeof(buffer_bitmap_info.bmiHeader);
		buffer_bitmap_info.bmiHeader.biWidth = buffer_width;
		buffer_bitmap_info.bmiHeader.biHeight = buffer_height;
		buffer_bitmap_info.bmiHeader.biPlanes = 1;
		buffer_bitmap_info.bmiHeader.biBitCount = 32;
		buffer_bitmap_info.bmiHeader.biCompression = BI_RGB;

		//typedef struct tagBITMAPINFOHEADER {
		//	DWORD biSize;
		//	LONG  biWidth;
		//	LONG  biHeight;
		//	WORD  biPlanes;
		//	WORD  biBitCount;
		//	DWORD biCompression;
		//	DWORD biSizeImage;
		//	LONG  biXPelsPerMeter;
		//	LONG  biYPelsPerMeter;
		//	DWORD biClrUsed;
		//	DWORD biClrImportant;
		//} BITMAPINFOHEADER, * LPBITMAPINFOHEADER, * PBITMAPINFOHEADER;


	} break;

	default: {
		result = DefWindowProc(hwnd, uMsg, wParam, lParam);
	}

	}
		   return result;
}


int  WinMain(         HINSTANCE hInstance, HINSTANCE hPrevInstance,
	 LPSTR     lpCmdLine,   int       nShowCmd
) {

	// create window class

	WNDCLASS window_class = {};

	window_class.style = CS_HREDRAW | CS_VREDRAW ;   // make sure we draw horizontally and vertically
	window_class.lpszClassName = L"Pong Game Class";
	window_class.lpfnWndProc = window_callback;

	window_class.hInstance = hInstance;



	// Register Class

	 RegisterClass(&window_class);

	// create window



	// HWND window =CreateWindow(window_class.lpszClassName, "Pong Game", WS_OVERLAPPEDWINDOW, WS_VISIBLE, CW_USEDEFAULT, 1280, 720,0,0, hInstance, 0);
	 HWND window = CreateWindow(
		 window_class.lpszClassName,
		 L"Pong Game",
		 WS_OVERLAPPEDWINDOW | WS_VISIBLE,
		 CW_USEDEFAULT,
		 CW_USEDEFAULT,
		 1280,
		 720,
		 0,
		 0,
		 hInstance,
		 0);

	 HDC hdc = GetDC(window);   // obtein windows context

	// lpClassName,
		// lpWindowName,
		// dwStyle,
		// x,
		// y,
		// nWidth,
		// nHeight,
		// hWndParent,
		// hMenu,
		// hInstance,
		// lpParam
	 //) 

	 while (running) {

		 // input
		 MSG message;

		 while (PeekMessage(&message, window, 0, 0, PM_REMOVE)) {
		
			 TranslateMessage(&message);
			 DispatchMessage(&message);
		 }

		 // simulate

		 unsigned int* pixel = (unsigned int*)buffer_memory;

		 for (int y = 0; y < buffer_height;y++) {
			 for (int x = 0; x < buffer_width;x++) {
				 //*pixel++ = 0x00342818 * x + 0x00181818 * y;
				 //*pixel++ = 0xff00ff * x + 0x00ff00 * y;
				 *pixel++ = 0x000080FF * x + 0x0000FFFF * y;
			 }
		 }

		 // render
		 StretchDIBits(hdc, 0, 0, buffer_width, buffer_height, 0, 0, buffer_width, buffer_height, buffer_memory,
			                &buffer_bitmap_info,DIB_RGB_COLORS , SRCCOPY );


	 }

	 return 0;
}
//
//
//https://learn.microsoft.com/en-us/windows/win32/api/winbase/
//
//https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerclassa
//
//https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-createwindoww
//
//https://learn.microsoft.com/en-us/windows/win32/winmsg/window-styles