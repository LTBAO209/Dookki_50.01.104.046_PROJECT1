#pragma once
#include <iostream>
#include <string>
#include <Windows.h>
#include <conio.h>
using namespace std;

class Giaodien {
public:
	//Dịch con trỏ hiện tại tới tọa độ (x, y)
	static void gotoXY(int x, int y);

	//Đặt màu cho chữ
	static void SetColor(WORD color);

	//Màu nền cho chữ
	static void setBackgroundColor(WORD color);

	//Ẩn mật khẩu bằng dấu *
	static void maskInput(string& input);

	//In menu chọn tài khoản
	static void printAccountSelection();

	// In màn hình đăng nhập Admin 
	static void printAdminLogin();

	// In màn hình đăng nhập User 
	static void printUserLogin();

	// In menu Admin 
	static void printAdminMenu();

	// In menu User 
	static void printUserMenu();
};