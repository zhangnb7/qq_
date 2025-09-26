#define  _WINSOCK_DEPRECATED_NO_WARNINGS
#pragma once
#include"netmacro02.h"
#include <WinSock2.h>
#include <process.h>
//#pragma comment(lib,"Ws2_32.lib")
#include<iostream>
using namespace std;

class InetMedilator02;
class INet02 {

public:
	INet02():m_sock(INVALID_SOCKET), m_bRunning(true), Inet_Medilator02(nullptr){}
	virtual ~INet02() {}

	//初始化网络
	virtual bool initNet() = 0;

	//发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
	virtual bool sendData(char* data, int len, unsigned long to = 0) = 0;
	
	//接收数据
	virtual void recvData() = 0;
	//关闭网络
	virtual void iniunInitNet() = 0;
protected:
	SOCKET m_sock;
	bool m_bRunning;
	InetMedilator02* Inet_Medilator02;
};
