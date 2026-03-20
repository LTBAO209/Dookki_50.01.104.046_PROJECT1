#pragma once
#include <string>
#include <vector>
#include "Admin.h"
#include "TaikhoanUser.h"
#include "Thetu.h"
#include "LichSuGiaoDich.h"
using namespace std;

class ChucNangATM {
private:
	vector<Admin> danhSachAdmin;
	vector<TaikhoanUser> danhSachUser;
	vector<Thetu> danhSachTheTu;
	vector<vector<LichSuGiaoDich>> danhSachGiaoDich;
public:
	int timTheTu(const string& id) const;
	int timUser(const string& id) const;
	bool ktraTrungID(const string& id) const;
	string LayThoiGianHienTai() const;
	void TaiDuLieu();
	
	//Chuc nang Admin
	void XemDanhSachTheTu();
	bool ThemUser(const string &id, const string &tenUser, const double &soDu); //PIN và số dư và loại tiền tệ được khởi tạo mặc định
	bool XoaUser(const string& id);
	void MoKhoaUser(const string &id);

	//Chuc nang User
	void xemThongTinTaiKhoan(const string& idHienTai);
	bool RutTien(double soTien, const string& idHienTai);
	bool ChuyenTien(const string& idDen, const string& idHienTai, double soTien);
	void XemLichSuGiaoDich(const string& idHienTai);
	bool DoiMaPIN(const string& idHienTai);

	//Giao dien
	bool ChonTaiKhoan();
	bool DangNhapAdmin();
	string DangNhapUser();
	void MenuAdmin();
	void MenuUser();
	void XemDanhSachTaiKhoan();
};