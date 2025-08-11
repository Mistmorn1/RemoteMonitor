#include<iostream>
#include<stdio.h>
#include<easyx.h>
#include<Windows.h>
int main() {
	initgraph(1280, 720);
	//1.获得窗口句柄
	HWND hDeskWnd = GetDesktopWindow();
	//2.得到窗口桌面的HDC
	HDC hDeskDc = GetWindowDC(hDeskWnd);
	//Windows有很多的消息 WM_PAINT
	
	//3.获取桌面HDC的大小
	int dDeskWidth = GetDeviceCaps(hDeskDc, HORZRES) * 1.5;
	int dDeskHeigh = GetDeviceCaps(hDeskDc, VERTRES) * 1.5;
	printf_s("%d %d\n", dDeskHeigh, dDeskWidth);

	//4.创建一个空图片存储桌面图片
	IMAGE BackgroundPic(dDeskWidth, dDeskHeigh);
	HDC hImageDc = GetImageHDC(&BackgroundPic);

	//5.将桌面图片拷贝到空的hImageDc里
	while (1) {
		BitBlt(hImageDc, 0, 0, dDeskWidth, dDeskHeigh, hDeskDc, 0, 0, SRCCOPY);
		// 重新显示自身窗口，用于后续绘制
		saveimage(L"1.jpg", &BackgroundPic);
		loadimage(&BackgroundPic, L"1.jpg", 1280, 720);
		putimage(0, 0, 1280, 720, &BackgroundPic, 0, 0);
	}
	return 0;
}