#include <iostream>
#include"ChucNangATM.h"
#include "CongCuTapTin.h"
#include "Giaodien.h"
#include <fstream>

using namespace std;

int ChucNangATM::timTheTu(const string& id) const {
    //Linear Search
    for (int i = 0; i < danhSachTheTu.size(); ++i) {
        if (danhSachTheTu[i].getID() == id) return i;
    }
    return -1;
}

int ChucNangATM::timUser(const string& id) const {
    //Linear Search
    for (int i = 0; i < danhSachUser.size(); ++i) {
        if (danhSachUser[i].getID() == id) return i;
    }
    return -1;
}

bool ChucNangATM::ktraTrungID(const string& id) const {
    //Linear Search
    for (int i = 0; i < danhSachTheTu.size(); i++) {
        if (danhSachTheTu[i].getID() == id) {
            return true;
        }
    }
    return false;
}

string ChucNangATM::LayThoiGianHienTai() const {
    time_t bayGio = time(0);
    tm* tg = localtime(&bayGio);
    char boDem[20];
    strftime(boDem, 20, "%Y-%m-%d %H:%M:%S", tg);
    return string(boDem);
}

void ChucNangATM::TaiDuLieu() {
    danhSachAdmin = CongCuTapTin::TaiAdmin("Admin.txt"); //Đưa danh sách admin từ file lên vector 
    danhSachTheTu = CongCuTapTin::TaiTheTu("TheTu.txt"); //Đưa danh sách thẻ từ file lên vector 
    for (int i = 0; i < danhSachTheTu.size(); i++) {
        const Thetu& the = danhSachTheTu[i];

        //Đưa các file [ID].txt thành 1 vector 
        string id = the.getID();
        TaikhoanUser userMoi = CongCuTapTin::TaiUser(id); 
        danhSachUser.push_back(userMoi);

        //Đưa 1 file [LichSuID].txt thành 1 vector (vì 1 id có nhiều giao dịch)
        vector<LichSuGiaoDich> lichSuMoi = CongCuTapTin::TaiLichSuGiaoDich(id);
        danhSachGiaoDich.push_back(lichSuMoi);
    }
}

void ChucNangATM::XemDanhSachTheTu() {
	for (int i = 0; i < danhSachTheTu.size(); i++) {
		const Thetu& the = danhSachTheTu[i];
		cout << "Ma: " << the.getID() << ", PIN: " << the.getPIN() << endl;
	}
}

//Tạo thông tin User ban đầu 
bool ChucNangATM::ThemUser(const string& id, const string& tenUser, const double &soDu) {
    if (Thetu::rangBuocID(id) == false) {
        return false;
    }
    else if (ktraTrungID(id) == true) { //true là trùng 
        return false;
    }
    else {
        //Thêm tài khoản vào ds thẻ từ và lưu vào file (ghi đè lên toàn bộ)
        Thetu themoi = Thetu(id, "123456"); //Khởi tạo bằng constuctor 
        danhSachTheTu.push_back(themoi);
        CongCuTapTin::LuuTheTu(danhSachTheTu, "TheTu.txt");

        TaikhoanUser userMoi = TaikhoanUser(id, tenUser, soDu, "VND");
        danhSachUser.push_back(userMoi);
        //Lưu hoặc tạo file [ID].txt 
        CongCuTapTin::LuuUser(userMoi);

        LichSuGiaoDich gdMoi = LichSuGiaoDich(id, "", 0.0, "", ""); //Lịch sử trống cho user vừa tạo 
        vector<LichSuGiaoDich> IDgiaoDich;
        IDgiaoDich.push_back(gdMoi);
        danhSachGiaoDich.push_back(IDgiaoDich);

        //Tạo file lịch sử giao dịch trống;
        string tenLichSu = "LichSu" + id + ".txt";
        ofstream fileLichSu(tenLichSu);
        fileLichSu.close();
        return true;
    }
}

bool ChucNangATM::XoaUser(const string& id) {
    int index = timUser(id);
    if (index == -1) {
        cout << "Khong ton tai!" << endl;
        return false;
    }
    //Xóa khỏi các vector 
    int viTriThe = timTheTu(id);
    danhSachTheTu.erase(danhSachTheTu.begin() + viTriThe);
    danhSachUser.erase(danhSachUser.begin() + index);
    danhSachGiaoDich.erase(danhSachGiaoDich.begin() + index); 

    //Xóa các file 
    remove((id + ".txt").c_str());
    remove(("LichSu" + id + ".txt").c_str());
    CongCuTapTin::LuuTheTu(danhSachTheTu, "TheTu.txt"); //Lưu đè lên TheTu.txt để cập nhật thay đổi

    cout << "Xoa ok!" << endl;
    return true;
}

void ChucNangATM::MoKhoaUser(const string& id) {
    int viTriThe = timTheTu(id);
    danhSachTheTu[viTriThe].moKhoaThe();
    cout << "Mo khoa thanh cong!";
    CongCuTapTin::LuuTheTu(danhSachTheTu, "TheTu.txt");
}

void ChucNangATM::xemThongTinTaiKhoan(const string& idHienTai) {
    int index = timUser(idHienTai);
    if (index == -1) return;
    TaikhoanUser& tk = danhSachUser[index];
    cout << "Ma: " << tk.getID() << endl;
    cout << "Ten: " << tk.getTenTK() << endl;
    cout << "So du: " << tk.getSoDu() << " " << tk.getLoaiTienTe() << endl;
}

bool ChucNangATM::RutTien(double soTien, const string& idHienTai) {
    int index = timUser(idHienTai);
    if (index == -1) return false;
    TaikhoanUser& tk = danhSachUser[index];
    string xacNhan;
    cout << "Xac nhan rut " << soTien << "? (y/n): ";
    cin >> xacNhan;
    if (xacNhan != "y") {
        cout << "Huy!" << endl;
        return false;
    }
    if (tk.RutTien(soTien)) {
        LichSuGiaoDich gdMoi = LichSuGiaoDich(idHienTai, "Rut tien", soTien, LayThoiGianHienTai(), "");
        CongCuTapTin::ThemLichSuGiaoDich(idHienTai, gdMoi);
        danhSachGiaoDich[index].push_back(gdMoi);
        CongCuTapTin::LuuUser(tk);
        cout << "Rut thanh cong!" << endl;
        return true;
    }
    cout << "So tien sai!" << endl;
    return false;
}

bool ChucNangATM::ChuyenTien(const string& idDen, const string& idHienTai, double soTien) {
    int indexNguon = timUser(idHienTai);
    int indexDen = timUser(idDen);
    if (indexDen == -1) {
        cout << "Tai khoan den sai!" << endl;
        return false;
    }
    TaikhoanUser& tkNguon = danhSachUser[indexNguon];
    TaikhoanUser& tkDen = danhSachUser[indexDen];
    string xacNhan;
    cout << "Xac nhan chuyen " << soTien << " den " << idDen << "? (y/n): ";
    cin >> xacNhan;
    if (xacNhan != "y") {
        cout << "Huy!" << endl;
        return false;
    }
    if (tkNguon.ChuyenTien(tkDen, soTien)) {
        LichSuGiaoDich gdNguonMoi = LichSuGiaoDich(idHienTai, "Chuyen tien", soTien, LayThoiGianHienTai(), idDen);
        LichSuGiaoDich gdDenMoi = LichSuGiaoDich(idDen, "Nhan tien", soTien, LayThoiGianHienTai(), idHienTai);
        CongCuTapTin::ThemLichSuGiaoDich(idHienTai, gdNguonMoi);
        CongCuTapTin::ThemLichSuGiaoDich(idDen, gdDenMoi);
        danhSachGiaoDich[indexNguon].push_back(gdNguonMoi);
        danhSachGiaoDich[indexDen].push_back(gdDenMoi);

        CongCuTapTin::LuuUser(tkNguon);
        CongCuTapTin::LuuUser(tkDen);
        cout << "Chuyen tien thanh cong!" << endl;
        return true;
    }
    cout << "So tien sai!" << endl;
    return false;
}

void ChucNangATM::XemLichSuGiaoDich(const string& idHienTai) {
    int index = timUser(idHienTai);
    if (index == -1) return;
    cout << "Lich su:" << endl;
    vector<LichSuGiaoDich> IDgiaodich = danhSachGiaoDich[index];
    for (int i = 0; i < IDgiaodich.size(); i++) {
        cout << IDgiaodich[i].ChuyenThanhChuoi() << endl;
    }
}

bool ChucNangATM::DoiMaPIN(const string& idHienTai) {
    string pinCu, pinMoi, xacNhan;
    int viTri = timTheTu(idHienTai);
    if (viTri == -1) return false;

    Thetu &the = danhSachTheTu[viTri]; //Sử dụng tham chiếu để ds thẻ từ được đổi mật khẩu cùng với the 
    cout << "PIN cu: ";
    Giaodien::maskInput(pinCu); //Chỗ này hàm _getch() đọc từng kí tự người dùng nhập 
    if (!the.kiemTraPIN(pinCu)) {
        cout << "PIN cu sai!" << endl;
        return false;
    }
    cout << "PIN moi: ";
    Giaodien::maskInput(pinMoi);
    cout << "Xac nhan: ";
    Giaodien::maskInput(xacNhan);

    if (pinMoi != xacNhan) {
        cout << "Khong khop!" << endl;
        return false;
    }
    if (the.doiMaPin(pinMoi)) {
        CongCuTapTin::LuuTheTu(danhSachTheTu, "TheTu.txt");
        cout << "Doi ma PIN thanh cong!" << endl;
        return true;
    }
    cout << "PIN moi sai!" << endl;
    return false;
}
bool ChucNangATM::ChonTaiKhoan() {
    Giaodien::printAccountSelection();
    int chon;
    if (chon = 1) {
        DangNhapAdmin();
    }
    else {
        DangNhapUser();
    }
}
bool ChucNangATM::DangNhapAdmin() {
    Giaodien::printAdminLogin();
    string ten, mk;
    cout << "Ten: ";
    cin >> ten;
    cout << "Mat khau: ";
    Giaodien::maskInput(mk);
    for (int i = 0; i < danhSachAdmin.size(); i++) {
        Admin qlv = danhSachAdmin[i];
        if (qlv.xacThuc(ten, mk)) return true;
    }
    cout << "Sai thong tin!" << endl;
    return false;
}

 string ChucNangATM::DangNhapUser() {
    Giaodien::printUserLogin();
    string id, pin;
    cout << "Ma so: ";
    cin >> id;
    int lanThu = 0;
    int viTri = timTheTu(id);
    if (viTri == -1 || danhSachTheTu[viTri].getKhoa() == true) {
        cout << "Tai khoan khong ton tai hoac bi khoa!" << endl;
        return "";
    }
    Thetu& the = danhSachTheTu[viTri];
    while (lanThu < 3) {
        cout << "Ma PIN: ";
        Giaodien::maskInput(pin);
        if (the.kiemTraPIN(pin)) {
            if (the.getLanDauDangNhap()) {
                cout << "Lan dau, doi PIN." << endl;
                DoiMaPIN(id);
            }
            return id;
        }
        lanThu++;
        cout << "Sai PIN! Con " << (3 - lanThu) << " lan." << endl;
    }
    the.khoaThe();
    CongCuTapTin::LuuTheTu(danhSachTheTu, "TheTu.txt");
    cout << "Bi khoa!" << endl;
    return "";
}

 void ChucNangATM::MenuAdmin() {
     int chon;
     while (chon != 5) {
         Giaodien::printAdminMenu();
         cin >> chon;
         if (chon == 1) XemDanhSachTheTu();
         else if (chon == 2) {
             string id, ten;
             double sd;
             cout << "ID (14 so): ";
             cin >> id;
             cout << "Ten tai khoan: ";
             cin.ignore(); //Xóa \n trong bộ nhớ đệm;
             getline(cin, ten); //Để nhập tên khoảng trắng 
             cout << "So du: ";
             cin >> sd;
             ThemUser(id, ten, sd);
         }
         else if (chon == 3) {
             string id;
             cout << "Nhap ID can xoa: ";
             cin >> id;
             XoaUser(id);
         }
         else if (chon == 4) {
             string id;
             cout << "Nhap ID mo khoa: ";
             cin >> id;
             MoKhoaUser(id);
         }
         else if (chon == 5) {
             ChonTaiKhoan();
         }
         else cout << "Sai!" << endl;
     }
 }

