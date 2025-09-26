#pragma once
#include"mediator02/INetMediator02.h"
#include"net02/netmacro02.h"
#include"mysql02/CMySql.h"
#include<map>
#include<iostream>
using namespace std;

class CKernel02;
typedef void (CKernel02::* PFUN)(char* data, int len, unsigned long from);
class CKernel02{


public:
	CKernel02();
	~CKernel02();
	//打开服务器
	bool startServer();
	//关闭服务器
	void closeServer();

	//获取当前登录用户信息与好友信息
	void getUserinfoAndFriendInfo(int userId);
	//根据id查询用户信息
	void getInfoById(int id, STRU_FRIEND_INFO* info/*查到用户信息作为参数返回给调用参数*/);
	//处理所有接收的数据
	void dealData(char* data, int len, unsigned long from);

	//定义静态的CKernel类指针
	static CKernel02* pKernel;

	//绑定协议头和处理函数（往函数地址组里面存值）
	void setProtocol();
	//处理注册请求
	void dealRegisterRq(char* data, int len, unsigned long from);
	//处理登录请求
	void dealLoginRq(char* data, int len, unsigned long from);
	//处理聊天请求
	void dealChatRq(char* data, int len, unsigned long from);
	//处理下线请求
	void dealOfflinRq(char* data, int len, unsigned long from);
	//处理添加好友请求
	void dealAddFrirndRq(char* data, int len, unsigned long from);
	//处理添加好友回复
	void dealAddFrirndRs(char* data, int len, unsigned long from);
private:
	InetMedilator02* m_pMediator;
	CMySql m_sql02;

	PFUN m_vecProtocol[DEF_PROTOCOL_COUNT];

	map<int, SOCKET> m_mapIdToSocket;
};


