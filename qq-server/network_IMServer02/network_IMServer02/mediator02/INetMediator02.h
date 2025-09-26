#define  _WINSOCK_DEPRECATED_NO_WARNINGS
#pragma once
#include<iostream>
using namespace std;


class INet02;
class InetMedilator02 {

public:
	InetMedilator02():m_pNet(nullptr){}
	virtual ~InetMedilator02() {}

	//初始化网络
	virtual bool initNet() = 0;

	//接收数据(data:发送数据的内容，1en:发送数据长度，forr:接收谁的，UDP协议是ip，TCP协议是socket)
	virtual void recvData(char* data, int len, unsigned long forr) = 0;

	//发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
	virtual bool sendData(char* data, int len, unsigned long to = 0) = 0;

	//关闭网络
	virtual void iniunInitNet() = 0;
protected:
	INet02* m_pNet;
};