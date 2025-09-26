//#pragma once
//#include"INet02.h"
//
//class Udp02 :public INet02
//{
//public:
//
//	
//	Udp02(InetMedilator02* p);
//	~Udp02();
//
//	初始化网络
//	bool initNet();
//
//	接收数据的线程函数
//	static unsigned __stdcall recvThread(void* lpVoid);
//
//	接收数据
//	void recvData();
//
//	发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
//	bool sendData(char* data, int len, unsigned long to = 0);
//
//	关闭网络
//	void iniunInitNet();
//
//protected:
//	HANDLE m_handle;
//
//};