#include <iostream>
#include <sstream>
#include "LichSuGiaoDich.h"
using namespace std;

LichSuGiaoDich::LichSuGiaoDich(const string& id, const string& loaiGiaoDich, const double& soTienGiaoDich, const string& thoiGianGiaoDich, const string& idTKDen) {
	this->id = id;
	this->loaiGiaoDich = loaiGiaoDich;
	this->soTienGiaoDich = soTienGiaoDich;
	this->thoiGianGiaoDich = thoiGianGiaoDich;
	this->idTKDen = idTKDen;
}

string LichSuGiaoDich::getID() const {
	return id;
}

string LichSuGiaoDich::getLoaiGD() const {
	return loaiGiaoDich;
}

double LichSuGiaoDich::getSoTienGD() const {
	return soTienGiaoDich;
}

string LichSuGiaoDich::getThoiGianGD() const {
	return thoiGianGiaoDich;
}

string LichSuGiaoDich::ChuyenThanhChuoi() const {
    stringstream ss;
    ss << id << "|" << loaiGiaoDich << "|" << soTienGiaoDich << "|" << thoiGianGiaoDich << "|" << idTKDen;
    return ss.str();
}

LichSuGiaoDich LichSuGiaoDich::TaoTuChuoi(const string& chuoi) {
    stringstream ss(chuoi);
    string maTK, loai, tg, maDen;
    double tien;
    getline(ss, maTK, '|');
    getline(ss, loai, '|');
    ss >> tien;
    getline(ss, tg, '|');
    getline(ss, maDen, '|');
    return LichSuGiaoDich(maTK, loai, tien, tg, maDen);
}