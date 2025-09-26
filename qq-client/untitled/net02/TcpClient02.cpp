#include "TcpClient02.h"
#include"../mediator02/TcpClientMediator02.h"

TcpClient02::TcpClient02(InetMedilator02* p) :m_handle(nullptr)
{
	Inet_Medilator02 = p;
}

TcpClient02::~TcpClient02()
{
}

bool TcpClient02::initNet()
{
	WORD version = MAKEWORD(DEF_VERSION_HIGH, DEF_VERSION_LOW);
	WSADATA data = {};
	int err = WSAStartup(version, &data);
	if (err != 0) {
		cout << "WSAStartup fail" << endl;
		return false;
	}
	if (HIBYTE(data.wVersion) != 2 || LOBYTE(data.wVersion) != 2) {
		cout << "WSAStartup Version error" << endl;
		return false;
	}

	m_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_sock == INVALID_SOCKET) {
		cout << "Socket error: " << WSAGetLastError() << endl;
		return false;
	}

	sockaddr_in addr = {};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(DEF_TCP_PORT);
	addr.sin_addr.S_un.S_addr = inet_addr(DEF_TCP_SERVER_IP);
	err = connect(m_sock, (sockaddr*)&addr, sizeof(addr));
	if (err == SOCKET_ERROR) {
		cout << "Connect error: " << WSAGetLastError() << endl;
		return false;
	}
	else {
		cout << "connect success" << endl;
	}

	m_handle = (HANDLE)_beginthreadex(nullptr, 0, &recvThread, this, 0, nullptr);
	return true;
	
}


unsigned __stdcall TcpClient02::recvThread(void* lpVoid)
{
	TcpClient02* pThis = (TcpClient02*)lpVoid;
	pThis->recvData();
	return 1;
}

void TcpClient02::recvData()
{
	//       ݳ   
	int recvBuf = 0;
	//      ĳ   
	int n = 0;
	//  ¼һ     л    ˶       
	int offset = 0;
	while (m_bRunning)
	{
		n = recv(m_sock, (char*)&recvBuf, sizeof(int), 0);
		if (n > 0) {
			//   ճɹ          ݳ   new ռ 
			char* pack = new char[recvBuf];
			offset = 0; /*	 ⲿѭ          հ   ֱ   m_bRunning Ϊ false  
							 ڲ ѭ          հ      ݣ ֱ              ɣ recvBuf Ϊ 0    */
			while (recvBuf > 0) {
				n = recv(m_sock, pack + offset, recvBuf, 0);
				if (n > 0) {
					recvBuf -= n;
					offset += n;
				}
				else {
					cout << "TcpClient::recvData error1: " << WSAGetLastError() << endl;
					break;
				}
			}
            //4  TOD0:    һ     ɹ    ѽ  յ      ݴ    н     (  ʱoffset     ݵĳ   )
			//   ͵  ս     
			Inet_Medilator02->recvData(pack, offset, m_sock);
			cout << "TcpClient02::recvData:" << pack << endl;
		}
		else {
			cout << "TcpClient::recvData error2: " << WSAGetLastError() << endl;
			break;
		}
	}
}

bool TcpClient02::sendData(char* data, int len, unsigned long to)
{
	cout << __func__ << endl;
	//У     ݺϷ   
	if (!data || len <= 0) {
		cout << "TcpClient::sendData paramater error1" << endl;
		return false;
	}
	//   ȣ 
	int result = 0;
	result = send(m_sock, (char*)&len, sizeof(int), 0);
	if (result == SOCKET_ERROR) {
		cout << "TcpClient::sendData error2: " << WSAGetLastError() << endl;
		return false;
	}
	//   ݣ 
	result = send(m_sock, data, len, 0);
	if (result == SOCKET_ERROR) {
		cout << "TcpClient::sendData error3: " << WSAGetLastError() << endl;
		return false;
	}
	return true;
}

void TcpClient02::iniunInitNet()
{
	m_bRunning = false;
	if (m_handle) {
		// WaitForSingle0bject ȴ m_handle   ߳ 1000ms Ժ        ֵ  WAIT_TIMEOUT   ʹ    ̻߳ û н       
		if (WAIT_TIMEOUT == WaitForSingleObject(m_handle, 1000)) {
			//  ߳ û   Լ             ǿ  ɱ ̣߳    ǲ һ  ʼ  ǿ  ɱ  
			TerminateThread(m_handle, -1);
		}
		// 2   رվ  
		CloseHandle(m_handle);
		m_handle = nullptr;
	}
	if (m_sock != INVALID_SOCKET) {
		closesocket(m_sock);
		m_sock = INVALID_SOCKET;
	}
	WSACleanup();
}
