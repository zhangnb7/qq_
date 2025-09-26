#include"CKernel02.h"
#include"mediator02/TcpServerMediator02.h"
#include"net02/netmacro02.h"
#include<iostream>
using namespace std;

CKernel02* CKernel02::pKernel = nullptr;
CKernel02::CKernel02():m_pMediator(nullptr)
{
	pKernel = this;
	setProtocol();
	
}

CKernel02::~CKernel02()
{
	closeServer();
}
//打开服务器
bool CKernel02::startServer()
{
	m_pMediator = new TcpServerMediator02;
	if (!m_pMediator->initNet()) {
		cout << "打开服务端网络失败" << endl;
		return false;
	}

	char host[] = "127.0.0.1";
	char user[] = "root";
	char pass[] = "root";
	char db[] = "20240110im";

	if (!m_sql02.ConnectMySql(host, user, pass, db)) {
		cout << "连接数据库失败" << endl;
		return false;
	}
	return true;
}
//关闭服务器
void CKernel02::closeServer()
{
	if (!m_pMediator) {
		m_pMediator->iniunInitNet();
		delete m_pMediator;
		m_pMediator = nullptr;
	}
}
//获取当前登录用户信息与好友信息
void CKernel02::getUserinfoAndFriendInfo(int userId)
{
	cout << __func__ << endl;
	// 根据自己的id查询自己的信息
	STRU_FRIEND_INFO userInfo;
	getInfoById(userId, &userInfo);
	// 把自己的信息发回给客户端
	if (m_mapIdToSocket.count(userId) > 0) {
		m_pMediator->sendData((char*)&userInfo, sizeof(userInfo), m_mapIdToSocket[userId]);
	}
	else {
		cout << "m_mapIdToSocket没有id" << userId << endl;
		return;
	}

	// 根据自己的id查询好友的id列表
	list<string> lstStr;
	char sql[1024] = "";
	sprintf_s(sql, "select idB from t_friend where idA =%d;", userId);
	if (!m_sql02.SelectMySql(sql, 1, lstStr)) {
		cout << "查询失败：" << sql << endl;
		return;
	}
	//遍历好友的id列表
	int friendId = 0;
	STRU_FRIEND_INFO frindInfo;
	while (lstStr.size() > 0) {
		//取出每个好友的id
		friendId = stoi(lstStr.front());
		lstStr.pop_front();
		//根据好友的id查询好友的信息
		getInfoById(friendId, &frindInfo);
		// 把好友的信息发回给客户端
		if (m_mapIdToSocket.count(userId) > 0) {
			m_pMediator->sendData((char*)&frindInfo, sizeof(frindInfo), m_mapIdToSocket[userId]);
		}
		else {
			cout << "m_mapIdToSocket没有id:" << userId << endl;
			return;
		}
		//判断是否在线
		if (m_mapIdToSocket.count(friendId) > 0) {
			m_pMediator->sendData((char*)&userInfo, sizeof(userInfo), m_mapIdToSocket[friendId]);
		}
	}
}
//根据id查询用户信息
void CKernel02::getInfoById(int id, STRU_FRIEND_INFO* info)
{
	cout << __func__ << endl;

	info->id = id;
	if (m_mapIdToSocket.count(id) > 0) {
		info->status = DEF_STATUS_ONLLNE;
	}
	else {
		info->status = DEF_STATUS_OFFLLNE;
	}

	list<string> istStr;
	char sql[1024] = "";
	sprintf_s(sql, "select name,feeling,iconid from t_user where id = %d; ", id);
	if (!m_sql02.SelectMySql(sql, 3, istStr)) {
		cout << "查询数据库失败：" << sql << endl;
		return;
	}

	if (3 == istStr.size()) {
		strcpy_s(info->name, sizeof(info->name), istStr.front().c_str());
		istStr.pop_front();

		strcpy_s(info->feeling, sizeof(info->feeling), istStr.front().c_str());
		istStr.pop_front();
		info->iconId = stoi(istStr.front());
		istStr.pop_front();
	}
	else {
		cout << "查询昵称，签名，头像id错误：" << sql << endl;
	}
}
//处理所有接收的数据
void CKernel02::dealData(char* data, int len, unsigned long from)
{
	cout << __func__ << endl;
	//取出协议头
	PackType type = *(PackType*)data;

	//根据协议头计算出数组下标
	int index = type - DEF_PROTOCOL_BASE - 1;

	//判断数组在有效范围内
	if (index >= 0 && index < DEF_PROTOCOL_COUNT) {
		PFUN pf = m_vecProtocol[index];
		if (pf != nullptr) {
			(this->*pf)(data, len, from);
		}
		else {
			//说明:1、协议头没绑定;2、结构体定义的时候协头赋值错误
			cout << "type2" << type << endl;
		}
	}
	else {
		//说明:1、type不是在结构体最开头声明的;2、发送和接收函数有问题
		cout << "type1" << type << endl;
	}
	delete[] data;
}
//绑定协议头和处理函数（往函数地址组里面存值）
void CKernel02::setProtocol()
{
	cout << __func__ << endl;
	//数组初始化0
	memset(m_vecProtocol, 0, sizeof(m_vecProtocol));
	//绑定协议头和处理函数
	m_vecProtocol[DEF_PROTOCOL_REGISTER_RQ - DEF_PROTOCOL_BASE - 1] = &CKernel02::dealRegisterRq;
	m_vecProtocol[DEF_PROTOCOL_LOGIN_RQ - DEF_PROTOCOL_BASE - 1] = &CKernel02::dealLoginRq;
	m_vecProtocol[DEF_PROTOCOL_CHAT_RQ - DEF_PROTOCOL_BASE - 1] = &CKernel02::dealChatRq;
	m_vecProtocol[DEF_PROTOCOL_OFFLINE_RQ - DEF_PROTOCOL_BASE - 1] = &CKernel02::dealOfflinRq;
	m_vecProtocol[DEF_PROTOCOL_ADD_FREND_RQ - DEF_PROTOCOL_BASE - 1] = &CKernel02::dealAddFrirndRq;
	m_vecProtocol[DEF_PROTOCOL_ADD_FREND_RS - DEF_PROTOCOL_BASE - 1] = &CKernel02::dealAddFrirndRs;
}
//处理注册请求
void CKernel02::dealRegisterRq(char* data, int len, unsigned long from)
{
	cout << __func__ << endl;
	//拆包
	STRU_REGISTER_RQ* rq = (STRU_REGISTER_RQ*)data;
	//2、校验电话号码是否被注册
	//从数据库中，根据电话号码查询电话号码
	list<string> lsiStr;
	char sql[1024] = "";
	sprintf_s(sql, "select tel from t_user  where tel='%s';", rq->tel);
	if (!m_sql02.SelectMySql(sql, 1, lsiStr)) {
		//只有两个原因:1、没有连接数据库;
		//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
		cout << "查询数据库失败：" << sql << endl;
		return;
	}
	// 判断查询结果是否为空
	if (0 != lsiStr.size()) {
		//查询结果不为空，说明电话号码被注册过，注册失败 def register tel exists
		STRU_REGISTER_RS rs;
		rs.result = DEF_REGISTER_TEL_EXISTS;
		//给客户端回复注册结果
		m_pMediator->sendData((char*)&rs, sizeof(rs), from);
		return;
	}
	//3、校验昵称是否被注册
	//从数据库中，根据昵称查询昵称
	sprintf_s(sql, "select name from t_user where name='%s';", rq->name);
	if (!m_sql02.SelectMySql(sql, 1, lsiStr)) {
		//只有两个原因:1、没有连接数据库;
		//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
		cout << "查询数据库失败：" << sql << endl;
		return;
	}
	// 判断查询结果是否为空
	if (0 != lsiStr.size()) {
		//查询结果不为空，说明电话号码被注册过，注册失败 def register tel exists
		STRU_REGISTER_RS rs;
		rs.result = DEF_REGISTER_NAME_EXISTS;
		//给客户端回复注册结果
		m_pMediator->sendData((char*)&rs, sizeof(rs), from);
		return;
	}
	//4、把注册数据插入数据库
	sprintf_s(sql, "insert into t_user(name,tel,password,feeling,iconid) values ('%s','%s','%s','什么都没有写',8);", rq->name,rq->tel,rq->pass);
	if (!m_sql02.UpdateMySql(sql)) {
		//只有两个原因:1、没有连接数据库;
		//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
		cout << "插入数据库失败：" << sql << endl;
		return;
	}

	//5、注册成功
	STRU_REGISTER_RS rs;
	rs.result = DEF_REGISTER_SUCCESS;
	//给客户端回复注册结果
	m_pMediator->sendData((char*)&rs, sizeof(rs), from);
}
//处理登录请求
void CKernel02::dealLoginRq(char* data, int len, unsigned long from)
{
	cout << __func__ << endl;
	//拆包
	STRU_LOGIN_RQ* rq = (STRU_LOGIN_RQ*)data;
	//2、校验电话号码是否被注册
	//从数据库中，根据电话号码查询电话号码
	list<string> lsiStr;
	char sql[1024] = "";
	sprintf_s(sql, "select password,id from t_user  where tel='%s';", rq->tel);
	if (!m_sql02.SelectMySql(sql, 2, lsiStr)) {
		//只有两个原因:1、没有连接数据库;
		//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
		cout << "查询数据库失败：" << sql << endl;
		return;
	}
	// 判断查询结果是否为空
	STRU_LOGIN_RS rs;
	if (0 == lsiStr.size()) {
		//查询结果为空，说明电话号码没注册过，登录失败
		rs.result = DEF_LOGIN_TEL_NOT_EXISTS;
	}
	else {
		string pass = lsiStr.front();
		lsiStr.pop_front();

		int userId = stoi(lsiStr.front());
		lsiStr.pop_front();

		if (pass == rq->pass) {
			rs.result = DEF_LOGIN_SUCCESS;
			rs.userId = userId;
			m_mapIdToSocket[userId] = from;
			//给客户端回复注册结果
			m_pMediator->sendData((char*)&rs, sizeof(rs), from);
			getUserinfoAndFriendInfo(userId);
			return;
		}
		else {
			rs.result = DEF_LOGIN_PASSWORD_EXISTS;
		}
	}
	//给客户端回复注册结果
	m_pMediator->sendData((char*)&rs, sizeof(rs), from);
}
//处理聊天请求
void CKernel02::dealChatRq(char* data, int len, unsigned long from)
{
	cout << __func__ << endl;

	STRU_CHAT_RQ* rq = (STRU_CHAT_RQ*)data;

	if (m_mapIdToSocket.count(rq->frendID) > 0) {
		m_pMediator->sendData(data, len, m_mapIdToSocket[rq->frendID]);
	}
	else {
		STRU_CHAT_RS rs;
		rs.friendId = rq->frendID;
		m_pMediator->sendData((char*)&rs, sizeof(rs), from);
	}
}
//处理下线请求
void CKernel02::dealOfflinRq(char* data, int len, unsigned long from)
{
	cout << __func__ << endl;

	STRU_OFFLINE_RQ* rq = (STRU_OFFLINE_RQ*)data;

	//查询好友id、
	list<string> lstStr;
	char sql[1024] = "";
	sprintf_s(sql, "select idB from t_friend where idA = %d;", rq->userId);
	if (!m_sql02.SelectMySql(sql, 1, lstStr)) {
		//只有两个原因:1、没有连接数据库;
		//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
		cout << "查询数据库失败：" << sql << endl;
		return;
	}
	int friendId = 0;
	while (lstStr.size() > 0) {
		friendId = stoi(lstStr.front());
		lstStr.pop_front();

		if (m_mapIdToSocket.count(friendId) > 0) {
			m_pMediator->sendData(data, len, m_mapIdToSocket[friendId]);
		}

		
	}
auto ite = m_mapIdToSocket.find(rq->userId);
		if (ite != m_mapIdToSocket.end()) {
			closesocket(ite->second);
			m_mapIdToSocket.erase(ite);
		}
}
//处理添加好友请求
void CKernel02::dealAddFrirndRq(char* data, int len, unsigned long from)
{
	cout << __func__ << endl;
	STRU_ADD_FREND_RQ* rq = (STRU_ADD_FREND_RQ*)data;

	list<string> lsiStr;
	char sql[1024] = "";
	sprintf_s(sql, "select id from t_user  where name='%s';", rq->frendName);
	if (!m_sql02.SelectMySql(sql, 2, lsiStr)) {
		//只有两个原因:1、没有连接数据库;
		//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
		cout << "查询数据库失败：" << sql << endl;
		return;
	}
	cout << "sql：" << endl;
	// 判断查询结果是否为空
	if (0 == lsiStr.size()) {
		//查询结果为空，说明昵称不存在，
		STRU_ADD_FREND_RS rs;
		rs.type = DEF_ADD_FREND_NOT_EXISTS;
		strcpy_s(rs.frendName, sizeof(rs.frendName), rq->frendName);
		//给客户端回复注册结果
		m_pMediator->sendData((char*)&rs, sizeof(rs), from);
		cout << __func__ << "查询结果是空" << endl;
		return;
	}
	else {
		int friendId = stoi(lsiStr.front());
		lsiStr.pop_front();
		if (m_mapIdToSocket.count(friendId) > 0) {
			cout << "好友在线" << endl;
			m_pMediator->sendData(data, len, m_mapIdToSocket[friendId]);
		}
		else {
			cout << "不在线" << endl;
			STRU_ADD_FREND_RS rs;
			rs.result = DEF_ADD_FREND_OFFLINE;
			strcpy_s(rs.frendName, sizeof(rs.frendName), rq->frendName);
			cout << "不在线1" << endl;
			m_pMediator->sendData((char*)&rs, sizeof(rs), from);
			cout << "不在线2" << endl;
		}
	}
}
//处理添加好友回复
void CKernel02::dealAddFrirndRs(char* data, int len, unsigned long from)
{
	cout << __func__ << endl;
	STRU_ADD_FREND_RS* rs = (STRU_ADD_FREND_RS*)data;

	if (DEF_ADD_FREND_SUCCESS == rs->result) {



	char sql[1024] = "";
	sprintf_s(sql, "insert into t_friend values (%d,%d);", rs->frendid,rs->userid);
	if (!m_sql02.UpdateMySql(sql)) {
		//只有两个原因:1、没有连接数据库;
		//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
		cout << "查询数据库失败：" << sql << endl;
		return;
	}

	sprintf_s(sql, "insert into t_friend values (%d,%d);", rs->userid, rs->frendid);
		if (!m_sql02.UpdateMySql(sql)) {
			//只有两个原因:1、没有连接数据库;
			//2、sq1语句有语法错误，或者列名和表对应不上(把日志中打印的sq1语句拷贝到workbanch里面运行
			cout << "查询数据库失败：" << sql << endl;
			return;
		}

		getUserinfoAndFriendInfo(rs->frendid);
	}
	if (m_mapIdToSocket.count(rs->userid) > 0) {
		m_pMediator->sendData(data, len, m_mapIdToSocket[rs->userid]);
	}
	

}


