//#include"TcpClientMediator02.h"
//#include"../net02/TcpClient02.h"
//
//
//TcpClientMediator02::TcpClientMediator02() {
//	m_pNet = new TcpClient02(this);
//}
//TcpClientMediator02::~TcpClientMediator02() {
//	if (m_pNet) {
//		m_pNet->iniunInitNet();
//		delete m_pNet;
//		m_pNet = nullptr;
//	}
//}
//
////初始化网络
//bool TcpClientMediator02::initNet() { return m_pNet->initNet(); }
//
////接收数据
//void TcpClientMediator02::recvData(char* data, int len, unsigned long forr) {
//	cout << "TcpClientMediator02::recvData:" << data <<"	len:"<<len << endl;
//}
//
////发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
//bool TcpClientMediator02::sendData(char* data, int len, unsigned long to) { return m_pNet->sendData(data, len, to); }
//
////关闭网络
//void TcpClientMediator02::iniunInitNet() {
//	cout << "TcpClientMediator02::iniunInitNet" << endl;
//	m_pNet->iniunInitNet();
//}