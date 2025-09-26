//#include "Udp02.h"
//#include"../mediator02/UdpMediator02.h"
//
//
//Udp02::Udp02(InetMedilator02* p):m_handle(nullptr)
//{
//    Inet_Medilator02 = p;
//}
//
//Udp02::~Udp02()
//{
//}
//
//bool Udp02::initNet()
//{
//    // 加载库  
//    WORD version = MAKEWORD(DEF_VERSION_HIGH, DEF_VERSION_LOW);
//    WSADATA data = {};
//    int err = WSAStartup(version, &data);
//    if (err != 0) {
//        cout << "WSAStartup failed" << endl;
//        return false;
//    }
//
//    // 加载库成功，判断加载的版本是否正确  
//    if (LOBYTE(data.wVersion) != 2 || HIBYTE(data.wVersion) != 2) {
//        cout << "WSAStartup version error" << endl;
//        return false;
//    }
//
//    // 创建套接字  
//    m_sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
//    if (m_sock == INVALID_SOCKET) {
//        cout << "socket error: " << WSAGetLastError() << endl;
//        return false;
//    }
//    cout << "Socket created successfully" << endl;
//
//    // 绑定ip端口号  
//    sockaddr_in addr;
//    addr.sin_family = AF_INET;
//    addr.sin_port = htons(DEF_UDP_PORT);
//    addr.sin_addr.S_un.S_addr = INADDR_ANY;
//
//    if (bind(m_sock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
//        cout << "bind error: " << WSAGetLastError() << endl;
//        return false;
//    }
//
//    cout << "bind success" << endl;
//
//    // 4、创建接收数据的线程
//    // CreateThread和ExistThread是一对，如果线程中使用了C++运行时库的函数(比如strcpy)，这些函数会中请空间但是不释放
//    // ExistThread退出线程的时候也不会释放这些空问，就会造成内存泄漏
//    // _beginthreadex和 _endthreadex是一对， _endthreadex会在线程退出的时候先回收空间，在调用ExistThread
//    m_handle = (HANDLE)_beginthreadex(nullptr/*安全级别，nullptr使用默认安全级别*/,
//        0/*堆栈大小,0表示使用默认堆栈大小，默认堆栈大小1M*/,
//        & recvThread/*线程函数的起始地址*/,
//        this/*线程函数的参数列表*/,
//        0/*初始化标志位，0表示线程创建即运行，还有一个挂起状态*/,
//        nullptr/*操作系统给线程分配的id，输出参数*/);
//
//    return true;
//	return false;
//}
//
////接收数据的函数
//unsigned __stdcall Udp02::recvThread(void* lpVoid)
//{
//    Udp02* pThis = (Udp02*)lpVoid;
//    pThis->recvData();
//    return 1;
//}
//
//void Udp02::recvData()
//{
//    
//    cout << __func__ << endl;
//    char recvBuf[4096] = "";
//    int nRecvNum = 0;
//    sockaddr_in from = {};
//    int size = sizeof(from);
//    while (m_handle) {
//        nRecvNum = recvfrom(m_sock, recvBuf, sizeof(recvBuf), 0, (sockaddr*)&from, &size);
//        if (nRecvNum > 0) {
//            // 接收数据成功，new一个新的空间，由处理数据的对象负责回收空问
//            char* pack = new char[nRecvNum];
//            // 把数据拷贝到新的空间中
//            memcpy_s(pack, nRecvNum, recvBuf, nRecvNum);
//            //发送到终结者类
//            Inet_Medilator02->recvData(pack, nRecvNum, from.sin_addr.S_un.S_addr);
//        }
//        else {
//            cout << "recvfrom error: " << WSAGetLastError() << endl;
//        }
//    }
//}
//
//bool Udp02::sendData(char* data, int len, unsigned long to)
//{
//   
//   
//    sockaddr_in toAddr = {};
//    toAddr.sin_family = AF_INET;
//    toAddr.sin_port = htons(DEF_UDP_PORT); // 使用目标端口  
//    toAddr.sin_addr.s_addr = to; // 将目标 IP 地址赋值给 sin_addr  
//
//    // 发送数据  
//    int sentLen = sendto(m_sock, data, len, 0, (sockaddr*)&toAddr, sizeof(toAddr));
//    if (sentLen == SOCKET_ERROR) {
//        cout << "sendto error: " << WSAGetLastError() << endl;
//        return false;
//    }
//    return true;
//}
//
//void Udp02::iniunInitNet()
//{
//    //1、回收线程资源
//    //操作系统在创建线程的时候会分配3个资源:线程id、线程句柄、内核对象
//    // 引用计数器为2
//    // 让引用计数器变成0 
//    //  2、关闭句柄
//    //1、结束线程工作
//    m_bRunning = false;
//    if (m_handle) {
//        // WaitForSingle0bject等待m_handle的线程1000ms以后，如果返回值是WAIT_TIMEOUT，就代表线程还没有结束工作
//        if (WAIT_TIMEOUT == WaitForSingleObject(m_handle, 1000)) {
//            // 线程没有自己结束工作，再强制杀线程，但是不一开始就强制杀死
//            TerminateThread(m_handle, -1);
//        }
//        // 2、关闭句柄
//        CloseHandle(m_handle);
//        m_handle = nullptr;
//    }
//
//    if (m_sock != INVALID_SOCKET) {
//        closesocket(m_sock);
//        m_sock = INVALID_SOCKET;
//    }
//    WSACleanup();
//}
