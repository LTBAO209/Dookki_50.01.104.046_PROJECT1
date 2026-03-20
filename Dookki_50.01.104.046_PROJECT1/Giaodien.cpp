#include "Giaodien.h"
using namespace std;

void Giaodien::gotoXY(int x, int y){
	HANDLE hConsoleOutput;
	COORD Cursor_an_Pos = { x, y };
	hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(hConsoleOutput, Cursor_an_Pos);
}

void Giaodien::SetColor(WORD color){
	HANDLE hConsoleOutput;
	hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;
	GetConsoleScreenBufferInfo(hConsoleOutput, &screen_buffer_info);

	WORD wAttributes = screen_buffer_info.wAttributes;
	color &= 0x000f;
	wAttributes &= 0xfff0;
	wAttributes |= color;

	SetConsoleTextAttribute(hConsoleOutput, wAttributes);
}

void Giaodien::setBackgroundColor(WORD color){
	HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;
	GetConsoleScreenBufferInfo(hConsoleOutput, &screen_buffer_info);

	WORD wAttributes = screen_buffer_info.wAttributes;
	color &= 0x000f;
	color <<= 4; // Dich trai 3 bit de phu hop voi mau nen
	wAttributes &= 0xff0f; // Cai 0 cho 1 bit chu nhay va 3 bit mau nen
	wAttributes |= color;

	SetConsoleTextAttribute(hConsoleOutput, wAttributes);
}

void Giaodien::maskInput(string& input) {
	input.clear();
	char ch;
	while ((ch = _getch()) != '\r') {
		if (ch == '\b') {
			if (!input.empty()) {
				input.pop_back();
				cout << "\b \b";
			}
		}
		else {
			input += ch;
			cout << '*';
		}
	}
	cout << endl;
}

void Giaodien::printAccountSelection() {
	system("cls");
	int x = 30;
	gotoXY(x, 3);
	SetColor(7);
	setBackgroundColor(2);
	cout << "                                    ";
	gotoXY(x, 4);
	cout << "             CHON TAI KHOAN         ";
	gotoXY(x, 5);
	cout << "                                    ";
	setBackgroundColor(0);
	gotoXY(x, 6);
	cout << "|                                    |";
	gotoXY(x, 7);
	cout << "| 1. Tai Khoan Amin                  |";
	gotoXY(x, 8);
	cout << "|                                    |";
	gotoXY(x, 9);
	cout << "| 2. Tai Khoan User                  |";
	gotoXY(x, 10);
	cout << "|                                    |";
	gotoXY(x, 11);
	cout << "--------------------------------------";
	gotoXY(x, 13);
	cout << "=> Nhap lua chon (1 hoac 2): ";
}

void Giaodien::printAdminLogin() {
	system("cls");
	int x = 30;
	SetColor(7);
	cout << "____________________________________";
	gotoXY(x, 3);
	setBackgroundColor(2);
	gotoXY(x, 4);
	cout << "                                    ";
	gotoXY(x, 5);
	cout << "           DANG NHAP AMIN           ";
	gotoXY(x, 6);
	cout << "                                    ";
	gotoXY(x, 7);
	setBackgroundColor(0);
	gotoXY(x, 8);
	cout << "------------------------------------";
	gotoXY(x, 10);
	cout << " User: ";
	gotoXY(x, 12);
	cout << " Pin:  ";
	gotoXY(x, 14);
	cout << "____________________________________";
	gotoXY(40, 16);
	cout << "                      ";
	gotoXY(40, 17);
	cout << "   Dang Nhap (Enter)  ";
	gotoXY(40, 18);
	cout << "                      ";
}

void Giaodien::printAdminMenu() {
	system("cls");
	int x = 30;
	gotoXY(x, 3);
	cout << "*************** MENU ***************";
	gotoXY(x, 5);
	cout << "     1. Xem danh sach tai khoan     ";
	gotoXY(x, 7);
	cout << "     2. Them tai khoan              ";
	gotoXY(x, 9);
	cout << "     3. Xoa tai khoan               ";
	gotoXY(x, 11);
	cout << "     4. Mo khoa tai khoan           ";
	gotoXY(x, 13);
	cout << "     5. Thoat                       ";
	gotoXY(x, 15);
	cout << "************************************";
	gotoXY(x, 17);
	cout << "  => Nhap lua chon (1 - 5): ";
}

void Giaodien::printUserLogin() {
	system("cls");
	int x = 30;
	SetColor(7);
	cout << "____________________________________";
	gotoXY(x, 3);
	setBackgroundColor(2);
	gotoXY(x, 4);
	cout << "                                    ";
	gotoXY(x, 5);
	cout << "           DANG NHAP USER           ";
	gotoXY(x, 6);
	cout << "                                    ";
	gotoXY(x, 7);
	setBackgroundColor(0);
	gotoXY(x, 8);
	cout << "------------------------------------";
	gotoXY(x, 10);
	cout << " ID:  ";
	gotoXY(x, 12);
	cout << " Pin: ";
	gotoXY(x, 14);
	cout << "____________________________________";
	gotoXY(40, 16);
	cout << "                      ";
	gotoXY(40, 17);
	cout << "   Dang Nhap (Enter)  ";
	gotoXY(40, 18);
	cout << "                      ";
}

void Giaodien::printUserMenu() {
	system("cls");
	int x = 30;
	gotoXY(x, 3);
	cout << "*************** MENU ***************";
	gotoXY(x, 5);
	cout << "     1. Xem thong tin tai khoan     ";
	gotoXY(x, 7);
	cout << "     2. Rut tien                    ";
	gotoXY(x, 9);
	cout << "     3. Chuyen tien                 ";
	gotoXY(x, 11);
	cout << "     4. Xem noi dung giao dich      ";
	gotoXY(x, 13);
	cout << "     5. Doi ma pin                  ";
	gotoXY(x, 15);
	cout << "     6. Thoat                       ";
	gotoXY(x, 17);
	cout << "************************************";
	gotoXY(x, 19);
	cout << "  => Nhap lua chon (1 - 5): ";
}