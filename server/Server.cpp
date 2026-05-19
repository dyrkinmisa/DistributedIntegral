/**
 * @file Server.cpp
 * @brief Ñåðâåðíîå ïðèëîæåíèå äëÿ ðàñïðåäåë¸ííîãî ÷èñëåííîãî èíòåãðèðîâàíèÿ
 *
 * Ñåðâåð ïðèíèìàåò îò ïîëüçîâàòåëÿ ïàðàìåòðû èíòåãðèðîâàíèÿ,
 * ðàñïðåäåëÿåò âû÷èñëåíèÿ ìåæäó ñåðâåðîì è êëèåíòîì
 * è ñîáèðàåò èòîãîâûé ðåçóëüòàò.
 */
#include <iostream>
#include <winsock2.h>
#include "Integrator.h"
#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(54000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);
    
    double a, b, h;
    
    std::cout << "Enter lower bound a: ";
    std::cin >> a;
    std::cout << "Enter upper bound b: ";
    std::cin >> b;
    std::cout << "Enter step h: ";
    std::cin >> h;
    std::cout << "Server waiting for client..." << std::endl;
   
    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
    double mid = (a + b) / 2.0;
    
    double data[3] = { mid, b, h };
    send(clientSocket, (char*)data, sizeof(data), 0);
    
    double serverResult = Integrator::integrateRange(a, mid, h);

    double clientResult;
    recv(clientSocket, (char*)&clientResult, sizeof(clientResult), 0);

    double total = serverResult + clientResult;
    std::cout << "Total result: " << total << std::endl;
   
    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
