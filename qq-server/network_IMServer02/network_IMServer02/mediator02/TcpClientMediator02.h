//#pragma once
//#include"INetMediator02.h"
//
//class TcpClientMediator02 :public InetMedilator02
//{
//public:
//	TcpClientMediator02();
//	~TcpClientMediator02();
//
//	//初始化网络
//	bool initNet();
//
//	//接收数据
//	void recvData(char* data, int len, unsigned long forr);
//
//	//发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
//	bool sendData(char* data, int len, unsigned long to);
//
//	//关闭网络
//	void iniunInitNet();
//
//};