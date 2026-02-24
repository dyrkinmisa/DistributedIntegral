/**
 * @file Client.cpp
 * @brief Клиентское приложение для распределённого численного интегрирования
 *
 * Клиент подключается к серверу, получает поддиапазон интегрирования,
 * вычисляет частичный результат и отправляет его обратно серверу.
 */
#include <winsock2.h>
#include <iostream>
#include "Integrator.h"

#pragma comment(lib, "ws2_32.lib")
 /**
  * @brief Точка входа клиентского приложения
  * @return Код завершения программы
  */
int main() {
    // Инициализация WinSock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    // Создание клиентского сокета
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(54000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    // Подключение к серверу
    connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr));
    // Получение поддиапазона интегрирования
    double data[3];
    recv(sock, (char*)data, sizeof(data), 0);

    double a = data[0];
    double b = data[1];
    double h = data[2];

    // Вычисление части интеграла
    double result = Integrator::integrateRange(a, b, h);
    // Отправка результата серверу
    send(sock, (char*)&result, sizeof(result), 0);
    // Очистка ресурсов
    closesocket(sock);
    WSACleanup();

    return 0;
}