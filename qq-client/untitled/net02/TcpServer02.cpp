//#include "TcpServer02.h"
//#include"../mediator02/TcpServerMediator02.h"
//TcpServer02::TcpServer02(InetMedilator02* p)
//{
//	Inet_Medilator02 = p;
//}

//TcpServer02::~TcpServer02()
//{
//}

//bool TcpServer02::initNet()
//{
//	WORD version = MAKEWORD(DEF_VERSION_HIGH, DEF_VERSION_LOW);
//	WSADATA data = {};
//	int err = WSAStartup(version, &data);
//	if (err != 0) {
//		cout << "WSAStartup fail" << endl;
//		return false;
//	}

//	if (HIBYTE(data.wVersion) != DEF_VERSION_HIGH || LOBYTE(data.wVersion) != DEF_VERSION_LOW) {
//		cout << "WSAStartup Version error" << endl;
//		return false;
//	}

//	// 创建套接字
//	m_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
//	if (m_sock == INVALID_SOCKET) {
//		cout << "socket error: " << WSAGetLastError() << endl;
//		return false;
//	}

//	// 绑定IP和端口
//	sockaddr_in addr = {};
//	addr.sin_family = AF_INET;
//	addr.sin_port = htons(DEF_TCP_PORT);
//	addr.sin_addr.S_un.S_addr = ADDR_ANY;
//	err = bind(m_sock, (sockaddr*)&addr, sizeof(addr));
//	if (err == SOCKET_ERROR) {
//		cout << "bind error: " << WSAGetLastError() << endl;
//		return false;
//	}

//	// 监听
//	err = listen(m_sock, DEF_LISTEN_QUEUE_LENGTH);
//	if (err == SOCKET_ERROR) {
//		cout << "listen error: " << WSAGetLastError() << endl;
//		return false;
//	}

//	//线程
//	HANDLE handle = (HANDLE)_beginthreadex(nullptr, 0, &acceptThread, this, 0, nullptr);
//	if (handle) {
//		m_listhandle.push_back(handle);
//	}


//	return true;
//}

////连接线程函数
//unsigned __stdcall TcpServer02::acceptThread(void* lpVoid)
//{
//	TcpServer02* pThis = (TcpServer02*)lpVoid;
//	sockaddr_in addr;
//	int addrSize = sizeof(addr);
//	HANDLE m_handle = nullptr;
//	SOCKET sock = INVALID_SOCKET;
//	unsigned int threadld = 0;
//	while (pThis->m_bRunning) {
//		//接收连接

//		sock = accept(pThis->m_sock, (sockaddr*)&addr, &addrSize);
//		if (sock == INVALID_SOCKET) {
//			cout << "TcpServer::acceptThread error: " << WSAGetLastError() << endl;
//		}
//		else {
//			// 接受连接成功，先打印客户端的ip
//			cout << "client ip" << inet_ntoa(addr.sin_addr) << endl;
//			//给当前连接成功的客户端创建一个接收数据的线程
//			m_handle = (HANDLE)_beginthreadex(nullptr, 0, &recvThread, pThis, 0, &threadld);
//			// 保存当前线程的句柄
//			if (m_handle) {
//				pThis->m_listhandle.push_back(m_handle);
//			}
//			//保存当前客户端连接成功产生的socket(用来接收数据)
//			pThis->m_mapThreadIdToSdcket[threadld] = sock;
//		}
//	}
//	return 1;
//}

////接收线程函数
//unsigned __stdcall TcpServer02::recvThread(void* lpVoid)
//{

//	TcpServer02* pThis = (TcpServer02*)lpVoid;
//	pThis->recvData();
//	return 1;
//}

//void TcpServer02::recvData()
//{
//    cout <<  __func__ << endl;
//	//休眠等待
//	Sleep(5);

//	//获取当前socket
//	SOCKET sock01 = m_mapThreadIdToSdcket[GetCurrentThreadId()];
//	if (!sock01 || INVALID_SOCKET == sock01) {
//		cout << "TcpServer::recvData socket error1" << endl;
//		return;
//	}
//	int recvBuf = 0;
//	int n = 0;
//	//记录一个包中积累了多少数据
//	int offset = 0;
//	while (m_bRunning)
//	{
//		n = recv(sock01, (char*)&recvBuf, sizeof(int), 0);
//		if (n > 0) {
//			//接收成功，根据数据长度new空间
//			char* pack = new char[recvBuf];
//			// 循环接收一个包的内容(因为发送的数据可能超过MSS大小，就会拆成几个包发过来，这时候就要循环接收数据组合成一个完整的包)
//			// recvBuf是剩余空间的大小，等于0的时候，说明空间写满数据了一个包接收完成了
//			// 接收一个新的包内容时，累计量要清零
//			//接收数据内容
//			offset = 0; /*	外部循环：负责接收包，直到 m_bRunning 为 false。
//							内部循环：负责接收包的内容，直到整个包接收完成（recvBuf 为 0）。*/
//			while (recvBuf > 0) {
//				n = recv(sock01, pack + offset, recvBuf, 0);
//				if (n > 0) {
//					recvBuf -= n;
//					offset += n;
//				}
//				else {
//					cout << "TcpServer::recvData error2: " << WSAGetLastError() << endl;
//					break;
//				}
//			}
//			//4、TOD0:接收一个包成功，把接收到的数据传给中介者类(此时offset是数据的长度)
//			//发送到终结者类
//			Inet_Medilator02->recvData(pack, offset, sock01);
//            cout << "TcpServer02::recvData:"<< endl;
//		}
//		else {
//			cout << "TcpServer::recvData error3: " << WSAGetLastError() << endl;
//			break;
//		}
//	}
//}

//bool TcpServer02::sendData(char* data, int len, unsigned long to)
//{

//	if (!data || len <= 0) {
//		cout << "TcpServer02::sendData paramater error1" << endl;
//		return false;
//	}

//	//长度：
//	int result = 0;
//	result = send(to, (char*)&len, sizeof(int), 0);
//	if (result == SOCKET_ERROR) {
//		cout << "TcpServer02::sendData error2: " << WSAGetLastError() << endl;
//		return false;
//	}
//	//内容：
//	result = send(to, data, len, 0);
//	if (result == SOCKET_ERROR) {
//		cout << "TcpServer02::sendData error3: " << WSAGetLastError() << endl;
//		return false;
//	}
//	return true;
//}

//void TcpServer02::iniunInitNet()
//{
//	m_bRunning = false;
//	HANDLE handle = nullptr;
//	for (auto ite = m_listhandle.begin(); ite != m_listhandle.end();) {
//		// 取出当前节点中保存的句柄
//		handle = *ite;
//		// 回收句柄的线程资源
//		if (handle) {
//			if (WAIT_TIMEOUT == WaitForSingleObject(handle, 1000)) {
//				TerminateThread(handle, -1);
//			}
//			// 2、关闭句柄
//			CloseHandle(handle);
//			handle = nullptr;
//		}
//		// 从1ist中移除当前无效节点，返回值是下一个有效节点
//		ite = m_listhandle.erase(ite);
//	}



//	if (m_sock && m_sock != INVALID_SOCKET) {
//		closesocket(m_sock);
//	}

//	SOCKET sock01 = INVALID_SOCKET;
//	for (auto ite = m_mapThreadIdToSdcket.begin(); ite != m_mapThreadIdToSdcket.end();) {
//		//取出当前节点中保存的socket
//		sock01 = ite->second;
//		//关闭套接字
//		if (sock01 && sock01 != INVALID_SOCKET) {
//			closesocket(sock01);
//		}
//		//把无效节点从map中移除，返回值是下一个有效节点
//		ite = m_mapThreadIdToSdcket.erase(ite);
//	}


//	WSACleanup();
//}
