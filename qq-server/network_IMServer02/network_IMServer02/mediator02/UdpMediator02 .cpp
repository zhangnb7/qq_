//#include"UdpMediator02.h"
//#include"../net02/Udp02.h"
//
//UdpMediator02::UdpMediator02(){
//	m_pNet = new Udp02(this);
//}
//UdpMediator02::~UdpMediator02(){
//	if (m_pNet) {
//		m_pNet->iniunInitNet();
//		delete m_pNet;
//		m_pNet = nullptr;
//	}
//}
//
////初始化网络
//bool UdpMediator02::initNet() { return m_pNet->initNet(); }
//
////接收数据
//void UdpMediator02::recvData(char* data, int len, unsigned long forr) {
//	cout << __func__<<"UdpMediator::recvData:	" << data << endl;
//}
//
////发送数据(data:发送数据的内容，1en:发送数据长度，to:发给谁，UDP协议是ip，TCP协议是socket)
//bool UdpMediator02::sendData(char* data, int len, unsigned long to) { return m_pNet->sendData(data, len, to); }
//
////关闭网络
//void UdpMediator02::iniunInitNet() {
//	cout << "UdpMediator::iniunInitNet" << endl;
//	m_pNet->iniunInitNet();
//}