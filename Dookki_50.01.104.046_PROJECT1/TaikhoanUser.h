#pragma once
#include <string>
using namespace std;

class TaikhoanUser {
private:
	string id;
	string tenTaiKhoan;
	double soDu;
	string loaiTienTe;
public:
	TaikhoanUser(const string &id, const string &tenTaiKhoan, const double &soDu, const string &loaiTienTe);
	string getID() const;
	string getTenTK() const;
	double getSoDu() const;
	string getLoaiTienTe() const;
	bool rangBuoc(double soTien, double toiThieu = 50000.0, double duTru = 50000.0);
	bool NapTien(double soTienNap);
	bool RutTien(double soTienRut);
	bool ChuyenTien(TaikhoanUser &tkDen, double soTienChuyen);
};