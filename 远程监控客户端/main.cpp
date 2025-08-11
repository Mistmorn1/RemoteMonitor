#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<string.h>
#include<easyx.h>
#include<Windows.h>
#pragma comment(lib, "ws2_32.lib")
struct pHearder
{
	int type; //文件类型,0是文本文件，1是二进制文件
	int size; //文件长度
};
int main() {
	//开启网络权限
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	//1.获取桌面图片
	HWND hDeskWnd = GetDesktopWindow();
	//2.获取桌面窗口绘图设备
	HDC hDeskDc = GetWindowDC(hDeskWnd);
	//3.获取桌面宽高
	int DeskWidth = GetDeviceCaps(hDeskDc, HORZRES)*1.5;
	int DeskHeight = GetDeviceCaps(hDeskDc, VERTRES)*1.5;
	//4.创建空图片
	IMAGE background(DeskWidth, DeskHeight);
	HDC backGroundHdc = GetImageHDC(&background);
	//创建socket
	SOCKET client_sock = socket(AF_INET, SOCK_STREAM, 0);
	if (INVALID_SOCKET == client_sock) {
		printf_s("create socket faild!!\n");
		return -1;
	}
	//连接服务器
	struct sockaddr_in target = {0};
	target.sin_port = htons(8080);
	target.sin_addr.s_addr = inet_addr("127.0.0.1");
	target.sin_family = AF_INET;
	if (-1 == connect(client_sock, (struct sockaddr*)&target, sizeof(struct sockaddr))){
		printf_s("connected fail!!\n");
			return -1;
	}
	//5.循环显示图片
	while (true)
	{
		//拷贝桌面图片
		BitBlt(backGroundHdc, 0, 0, DeskWidth, DeskHeight, hDeskDc, 0, 0, SRCCOPY);
		//保存图片
		saveimage(TEXT("c.jpg"), &background);
		//发送
		//1.先发送头部数据
		struct pHearder header = { 1 };
		FILE* file = fopen("c.jpg", "rb");
		if (nullptr == file) continue;
		//1.1获取文件大小
		fseek(file, 0, SEEK_END);
		header.size = ftell(file);
		fseek(file, 0, SEEK_SET);
		if (header.size <= 0) {
			fclose(file);
			continue;
		}
		//2.发送头
		int ret = send(client_sock, (char*)&header, sizeof(header), 0);
		if (ret <= 0) break;
		//3.发送图片数据
		char buf[1024] = { 0 };
		while (true)
		{
			ret = fread(buf, 1, 1024, file);
			if (ret <= 0) break;

			ret = send(client_sock, buf, ret, 0);
			if (ret <= 0) {
				fclose(file);
				goto end;
			}
		}
		fclose(file);
	}
end:
	closesocket(client_sock);
	return 0;
}