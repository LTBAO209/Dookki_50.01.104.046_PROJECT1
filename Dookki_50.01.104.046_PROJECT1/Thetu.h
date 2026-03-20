#pragma once
#include <string>
using namespace std;

class Thetu {
private:
	string id;
	string pin;
	bool khoa;
	bool lanDauDangNhap;
public:
	Thetu(const string& id, const string& pin);
	string getID() const;
	string getPIN() const;
	bool getKhoa() const;
	bool getLanDauDangNhap() const;
	void ganLanDauDangNhap(bool giaTri);
	static bool rangBuocID(const string& id); //Sử dụng static để có thể gọi hàm thoải mái mà không cần tạo đối tượng 
	static bool rangBuocPin(const string& pin);
	bool doiMaPin(const string& pinMoi, const string& pinMacDinh = "123456");
	bool kiemTraPIN(const string& pinNhap);
	void khoaThe();
	void moKhoaThe();
};