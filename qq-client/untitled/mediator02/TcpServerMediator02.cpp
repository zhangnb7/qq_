//#include"TcpServerMediator02.h"
//#include"../net02/TcpServer02.h"

//TcpServerMediator02::TcpServerMediator02() {
//	m_pNet = new TcpServer02(this);
//}
//TcpServerMediator02::~TcpServerMediator02() {
//	if (m_pNet) {
//		m_pNet->iniunInitNet();
//		delete m_pNet;
//		m_pNet = nullptr;
//	}
//}

////初始化网络
//bool TcpServerMediator02::initNet() {
//	return m_pNet->initNet();
//}

////接收数据
//void TcpServerMediator02::recvData(char* data, int len, unsigned long forr) {
//	cout << "TcpServerMediator02::recvData:	" << data << "	len:" << len << endl;
//	char s[] = "sdsdsdasdsf";
//	sendData(s, sizeof(s), forr);
//}

////发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
//bool TcpServerMediator02::sendData(char* data, int len, unsigned long to) { return m_pNet->sendData(data, len, to); }

////关闭网络
//void TcpServerMediator02::iniunInitNet() {
//	cout << "TcpServerMediator02::iniunInitNet" << endl;
//	m_pNet->iniunInitNet();
//}
