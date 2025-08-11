#define _CRT_SECURE_NO_WARNINGS
// Need to link with Ws2_32.lib


#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<easyx.h>

#pragma comment(lib, "ws2_32.lib")
SOCKET create_listen_socket(unsigned short port) {
	//2.创建用来监听的socket
	SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
	if (INVALID_SOCKET == sock) {
		printf("create socket fail!\n");
		return -1;
	}
	//3.绑定IP和端口
	struct sockaddr_in local = { 0 };
	local.sin_family = AF_INET;
	local.sin_port = htons(port);
	local.sin_addr.s_addr = inet_addr("0.0.0.0");
	if (-1 == bind(sock, (struct sockaddr*)&local, sizeof(local))) {
		printf("bind socket faild!!!\n");
		return -1;
	}
	//4.给socket开启监听属性
	if (-1 == listen(sock, 10)) {
		printf("listen is fail!!!\n");
		return -1;
	}
	return sock;
}

struct pHearder
{
	int type; //文件类型,0是文本文件，1是二进制文件
	int size; //文件长度
};

int main() {
	initgraph(1280, 720);
	IMAGE image;
	//1.开启网络权限
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);
	// 2.创建用来监听的listen_socket
	SOCKET listen_socket = create_listen_socket(8080);

	struct sockaddr_in cliend_addr;
	int socklen = sizeof(struct sockaddr_in);
	while (true)
	{
		//3.等待客户端连接
		SOCKET client_socket = accept(listen_socket, (struct sockaddr*)&cliend_addr, &socklen);
		if (INVALID_SOCKET == client_socket) continue;
		printf("new connect, ip:%s,port: %d\n", inet_ntoa(cliend_addr.sin_addr), ntohs(cliend_addr.sin_port));
		while (true) {
			//循环监听图片
			struct pHearder header;
			int ret = recv(client_socket, (char*)&header, sizeof(header), 0);
			if (ret <= 0) break;
			if (ret == 0) {

			}
			else if (ret == 1) {
				int size = header.size;//还剩多少没发出
				FILE* file = fopen("s.jpg", "wb");
				char buff[4096] = { 0 };
				while (size > 0) {
					ret = recv(client_socket, buff, 4096 > size ? size : 4096, 0);
					if (ret <= 0) { 
						if(nullptr!=file)
							fclose(file);
						goto end; 
					}
					size -= ret;
					if (nullptr != file)
						fwrite(buff, 1, ret, file);
				}
				if (nullptr != file)
					fclose(file);
			}
			//循环输出显示
			loadimage(&image, TEXT("s.jpg"), getwidth(), getheight());
			putimage(0, 0, &image);
		}
	end:
		closesocket(client_socket);

	}
	return 0;
}