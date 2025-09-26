//#pragma once
//#include"INet02.h"
//#include<map>
//#include<list>
//class TcpServer02 :public INet02
//{
//public:

//	TcpServer02(InetMedilator02* p);
//	~TcpServer02();

//	//初始化网络
//	bool initNet();

//	//接收连接的线程函数
//	static unsigned __stdcall acceptThread(void* lpVoid);

//	//接收数据的线程函数
//	static unsigned __stdcall recvThread(void* lpVoid);

//	//接收数据
//	void recvData();

//	//发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
//	bool sendData(char* data, int len, unsigned long to = 0);

//	//关闭网络
//	void iniunInitNet();

//private:
//	map<unsigned int, SOCKET>  m_mapThreadIdToSdcket;
//	list<HANDLE>  m_listhandle;
//};
