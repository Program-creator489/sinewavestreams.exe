#include <Windows.h>
#include <cmath>
#include <stdio.h>
#pragma comment(lib, "winmm.lib")
#define M_PI   3.14159265358979323846264338327950288
DWORD WINAPI sinewave1(LPVOID lpParam) {
	HDC hdc = GetDC(0); HWND wnd = GetDesktopWindow();
	int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
	double angle = 0;
	for (;;) {
		hdc = GetDC(0);
		for (float i = 0; i < sw + sh; i += 0.99f) {
			int a = sin(angle) * 20;
			BitBlt(hdc, i, 0, 1, sh, hdc, i, a, SRCCOPY);
			angle += M_PI / 5;
			DeleteObject(&a); DeleteObject(&i);
		}
		ReleaseDC(wnd, hdc);
		DeleteDC(hdc); DeleteObject(wnd); DeleteObject(&sw); DeleteObject(&sh); DeleteObject(&angle);
	}
}

DWORD WINAPI sinewave2(LPVOID lpParam) {
  HDC desk = GetDC(0); HWND wnd = GetDesktopWindow();
  int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
  double angle = 0;
  while (1) {
    desk = GetDC(0);
    for (float i = 0; i < sw + sh; i += 0.99f) {
      int a = sin(angle) * 100;
      BitBlt(desk, 0, i, sw, 1, desk, a, i, SRCCOPY);
      angle += M_PI / 40;
      DeleteObject(&i); DeleteObject(&a);
    }
    ReleaseDC(wnd, desk);
    DeleteDC(desk); DeleteObject(&sw); DeleteObject(&sh); DeleteObject(&angle);
  }
}

DWORD WINAPI sinewave3(LPVOID lpParam) {
	HDC desk = GetDC(0); HWND wnd = GetDesktopWindow();
	int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
	double angle = 0;
	while (1) {
		desk = GetDC(0);
		for (float i = 0; i < sw + sh; i += 0.99f) {
			int a = sin(angle) * 10;
			BitBlt(desk, 0, i, sw, 1, desk, a, i, SRCINVERT);
			BitBlt(desk, i, 0, 1, sh, desk, i, a, SRCINVERT);
			angle += M_PI / 80;
			DeleteObject(&i); DeleteObject(&a);
		}
		ReleaseDC(wnd, desk);
		DeleteDC(desk); DeleteObject(&sw); DeleteObject(&sh); DeleteObject(&angle);
	}
}

DWORD WINAPI sinewave4(LPVOID lpParam) {
  HDC desk = GetDC(0); HWND wnd = GetDesktopWindow();
  int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
  double angle = 0;
  while (1) {
    desk = GetDC(0);
    for (float i = 0; i < sw + sh; i += 0.99f) {
      int a = sin(angle) * 20;
      BitBlt(desk, 0, i, sw, 1, desk, a, i, NOTSRCERASE);
      angle += M_PI / 40;
      DeleteObject(&i); DeleteObject(&a);
    }
    ReleaseDC(wnd, desk);
    DeleteDC(desk); DeleteObject(&sw); DeleteObject(&sh); DeleteObject(&angle);
  }
}

DWORD WINAPI sinewave5(LPVOID lpParam) {
	HDC desk = GetDC(0); HWND wnd = GetDesktopWindow();
	int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
	double angle = 0;
	while (1) {
		desk = GetDC(0);
		for (float i = 0; i < sw + sh; i += 0.99f) {
			int a = sin(angle) * 10;
			BitBlt(desk, 0, i, sw, 1, desk, a, i, SRCINVERT);
			BitBlt(desk, i, 0, 1, sh, desk, i, a, SRCINVERT);
			angle += M_PI / 80;
			DeleteObject(&i); DeleteObject(&a);
		}
		ReleaseDC(wnd, desk);
		DeleteDC(desk); DeleteObject(&sw); DeleteObject(&sh); DeleteObject(&angle);
	}
}

VOID WINAPI sound1() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);

    unsigned char buffer[8000 * 30] = {};

    for (DWORD t = 0; t < sizeof(buffer); ++t) {
        buffer[t] = ((t>>6|t<<1)+(t>>5|t<<3|t>>3)|t>>2|t<<1);
    }

    WAVEHDR header = { (LPSTR)buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound2() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);

    unsigned char buffer[8000 * 30] = {};

    for (DWORD t = 0; t < sizeof(buffer); ++t) {
        buffer[t] = (t%25-(t>>2|15*t|t%227)-t>>3|(t>>2&1663*(t<<5)|(t>>3)%1544)/(t%17|t%2048|1)) & 255;
    }

    WAVEHDR header = { (LPSTR)buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound3() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);

    unsigned char buffer[8000 * 30] = {};

    for (DWORD t = 0; t < sizeof(buffer); ++t) {
        buffer[t] = (9 * t & t >> 4 | 5 * t & t >> 7 | 3 * t & t >> 10);
    }

    WAVEHDR header = { (LPSTR)buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound4() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);

    unsigned char buffer[8000 * 30] = {};

    for (DWORD t = 0; t < sizeof(buffer); ++t) {
        buffer[t] = ((t ^ t * (t >> (t >> 10 & 12) & 50) | t * 4));
    }

    WAVEHDR header = { (LPSTR)buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound5() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);

    unsigned char buffer[8000 * 30] = {};

    for (DWORD t = 0; t < sizeof(buffer); ++t) {
        buffer[t] = (t>>(t%32?4:3)|(t%128?t>>3:t>>3|t>>9));
    }

    WAVEHDR header = { (LPSTR)buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {

	HANDLE P1 = CreateThread(0, 0, sinewave1, 0, 0, 0);
	sound1();
	Sleep(30000);
	TerminateThread(P1, 0);
	CloseHandle(P1);
	Sleep(1000);

	HANDLE P2 = CreateThread(0, 0, sinewave2, 0, 0, 0);
	sound2();
	Sleep(30000);
	TerminateThread(P2, 0);
	CloseHandle(P2);
	Sleep(1000);

	HANDLE P3 = CreateThread(0, 0, sinewave3, 0, 0, 0);
	sound3();
	Sleep(30000);
	TerminateThread(P3, 0);
	CloseHandle(P3);
	Sleep(1000);

	HANDLE P4 = CreateThread(0, 0, sinewave4, 0, 0, 0);
	sound4();
	Sleep(30000);
	TerminateThread(P4, 0);
	CloseHandle(P4);
	Sleep(1000);

	HANDLE P5 = CreateThread(0, 0, sinewave5, 0, 0, 0);
	sound5();
	Sleep(30000);
	TerminateThread(P5, 0);
	CloseHandle(P5);
	Sleep(1000);

}