#include<iostream>
#include"CKernel02.h"
using namespace std;
//#include<WinSock2.h>
int main() {
	
	CKernel02 kernel;

	if (!kernel.startServer() ){
		cout << "打开服务器失败" << endl;
		return 1;
	}
	char s[] = "sdsdsdsd";
	//kernel->dealData(s,sizeof(s),23);

	while (true) {
		Sleep(5000);
		cout << "server is running" << endl;
	}

	return 0;
}