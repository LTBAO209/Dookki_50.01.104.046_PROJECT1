#pragma once
#include <string>
using namespace std;

class LichSuGiaoDich {
private:
	string id;
	string loaiGiaoDich;
	double soTienGiaoDich;
	string thoiGianGiaoDich;
	string idTKDen;
public:
	LichSuGiaoDich(const string& id, const string& loaiGiaoDich, const double& soTienGiaoDich, const string& thoiGianGiaoDich, const string &idTKDen);
	string getID() const;
	string getLoaiGD() const;
	double getSoTienGD() const;
	string getThoiGianGD() const;
	string getIDtaikhoanDen() const;

	//Chuyển đối tượng thành chuỗi 
	string ChuyenThanhChuoi() const;

	//Chuyển chuỗi thành đối tượng 
	static LichSuGiaoDich TaoTuChuoi(const string& chuoi);
};