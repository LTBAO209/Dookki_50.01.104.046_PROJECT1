#include "TaikhoanUser.h"
#include <cmath>
using namespace std;

TaikhoanUser::TaikhoanUser(const string& id, const string& tenTaiKhoan, const double& soDu, const string& loaiTienTe) {
	this->id = id;
	this->tenTaiKhoan = tenTaiKhoan;
	this->soDu = soDu;
	this->loaiTienTe = loaiTienTe;
}

string TaikhoanUser::getID() const {
	return id;
}

string TaikhoanUser::getTenTK() const {
	return tenTaiKhoan;
}

double TaikhoanUser::getSoDu() const {
	return soDu;
}

string TaikhoanUser::getLoaiTienTe() const {
	return loaiTienTe;
}

bool TaikhoanUser::rangBuoc(double soTien, double toiThieu = 50000.0, double duTru = 50000.0) {
	if (soTien < toiThieu || soTien >(soDu - duTru) || fmod(soTien, toiThieu) != 0) return false;
	return true;
}

bool TaikhoanUser::NapTien(double soTienNap) {
	if (soTienNap <= 10) {
		return false;
	}
	else {
		soDu += soTienNap;
		return true;
	}
}

bool TaikhoanUser::RutTien(double soTienRut) {
	if (!(rangBuoc(soTienRut))) {
		return false;
	}
	else {
		soDu -= soTienRut;
		return true;
	}
}

bool TaikhoanUser::ChuyenTien(TaikhoanUser& tkDen, double soTienChuyen) {
	if (!rangBuoc(soTienChuyen)) {
		return false;
	}
	else {
		tkDen.NapTien(soTienChuyen);
		return true;
	}
}