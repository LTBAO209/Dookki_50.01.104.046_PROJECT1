#include <iostream>
#include <cctype>
#include "Thetu.h"
using namespace std;

Thetu::Thetu(const string& id, const string& pin) {
	this->id = id;
	this->pin = pin;
	this->khoa = false;
	this->lanDauDangNhap = true;
}

string Thetu::getID() const {
	return id;
}

string Thetu::getPIN() const {
	return pin;
}

bool Thetu::getKhoa() const {
	return khoa;
}

bool Thetu::getLanDauDangNhap() const {
	return lanDauDangNhap;
}

void Thetu::ganLanDauDangNhap(bool giatri) {
	lanDauDangNhap = giatri;
}

bool Thetu::rangBuocID(const string& id) {
	if (id.length() != 14) return false; //Kiem tra do dai
	for (int i = 0; i < id.length(); ++i) {	//Kiem tra la so
		char kytu = id[i];
		if (!isdigit(kytu)) {
			return false;
		}
	}
	return true;
}

bool Thetu::rangBuocPin(const string& pin) {
	if (pin.length() != 14) return false; //kiem tra do dai
	for (int i = 0; i < pin.length(); ++i) {	//Kiem tra la so
		char kytu = pin[i];
		if (!isdigit(kytu)) {
			return false;
		}
	}
	return true;
}

bool Thetu::doiMaPin(const string& pinMoi, const string& pinMacDinh) {
	if (rangBuocPin(pinMoi) == false) return false;
	else if (pinMoi == pin || pinMoi == pinMacDinh) return false;
	else {
		pin = pinMoi;
		lanDauDangNhap = false;
		return true;
	}
}

bool Thetu::kiemTraPIN(const string &pinNhap) {
	return pin == pinNhap;
}

void Thetu::khoaThe() {
	khoa = true;
}

void Thetu::moKhoaThe() {
	khoa = false;
}



