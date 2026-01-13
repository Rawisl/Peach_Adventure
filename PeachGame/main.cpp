#include <Windows.h>
#define APP_CLASS L"PeachGameWindow"

//Test class Window Procedure
LRESULT CALLBACK WinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_DESTROY: // Khi người dùng bấm nút X đỏ chót
        PostQuitMessage(0); // Gửi tin nhắn "Nghỉ chơi" (WM_QUIT)
        return 0;

        // Sau này muốn xử lý chuột, phím thì viết thêm case vào đây

    default: // Những tin nhắn khác (resize, minimize...) để Windows tự lo
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
}

//REGISTER A NEW WINDOW CLASS
int WinMain(
	HINSTANCE hInstance, //Handle of a program instance, like an ID of Game program
	HINSTANCE hPrevInstance, // prevent app from being run more than once
	LPSTR lpCmdLine, //Alias for char* (?)
	int nCmdShow //How the window's state when display for the first time - Example: 0 = Running in background, 1 = Normal,2 = Minimize, 3 = Maximize
	)
{
	WNDCLASSEX wc;
	wc.cbSize = sizeof(WNDCLASSEX);

	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.hInstance = hInstance;

	wc.lpfnWndProc = (WNDPROC)WinProc; //Class that will handle user's actions 

	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hIcon = NULL;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wc.lpszMenuName = NULL;
	wc.lpszClassName = APP_CLASS; //Window class name
	wc.hIconSm = NULL;

	RegisterClassEx(&wc);
}