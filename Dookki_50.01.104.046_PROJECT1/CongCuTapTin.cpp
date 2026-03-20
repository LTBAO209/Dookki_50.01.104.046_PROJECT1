#include "CongCuTapTin.h"
#include <fstream>
#include <iostream>

using namespace std;

vector<Admin> CongCuTapTin::TaiAdmin(const string& tenFile) {
    vector<Admin> ds;
    ifstream file(tenFile);
    if (!file) {
        return ds; //Trả về danh sách rỗng nếu không đọc được file 
    }
    string Username, Password;
    while (file >> Username >> Password) {
        Admin adminMoi = Admin(Username, Password); // Tạo đối tượng Admin khởi tạo giá trị bằng constructor 
        ds.push_back(adminMoi);
    }
    file.close();
    return ds;
}

bool CongCuTapTin::LuuAdmin(const vector<Admin>& ds, const string& tenFile) {
    ofstream file(tenFile);
    if (!file) {
        return false;
    }
    for (int i = 0; i < ds.size(); i++) {
        const Admin& admin = ds[i];
        file << admin.getUsername() << " " << admin.getPassword() << endl;
    }
    file.close();
    return true;
}

vector<Thetu> CongCuTapTin::TaiTheTu(const string& tenFile) {
    vector<Thetu> ds;
    ifstream file(tenFile);
    if (!file) {
        return ds;
    }
    string id, pin;
    while (file >> id >> pin) {
        Thetu theMoi = Thetu(id, pin);
        ds.push_back(theMoi);
    }
    file.close();
    return ds;
}

bool CongCuTapTin::LuuTheTu(const vector<Thetu>& ds, const std::string& tenFile) {
    ofstream file(tenFile);
    if (!file) {
        return false;
    }
    for (int i = 0; i < ds.size(); i++) {
        const Thetu& thetu = ds[i];
        file << thetu.getID() << " " << thetu.getPIN() << endl;
    }
    file.close();
    return true;
}

TaikhoanUser CongCuTapTin::TaiUser(const string& ID) {
    string tenFile = ID + ".txt";
    ifstream file(tenFile);
    if (!file) {
        return TaikhoanUser("", "", 0.0, "VND");
    }
    string id, tenTaiKhoan, tienTe;
    double soDu;
    getline(file, id);
    getline(file, tenTaiKhoan);
    file >> soDu >> tienTe;
    file.close();
    return TaikhoanUser(id, tenTaiKhoan, soDu, tienTe);
}
//Tạo file [ID].txt để lưu thông tin user
bool CongCuTapTin::LuuUser(const TaikhoanUser& tk) {
    string tenFile = tk.getID() + ".txt";
    ofstream file(tenFile);
    if (!file) {
        return false;
    }
    file << tk.getID() << endl;
    file << tk.getTenTK() << endl;
    file << tk.getSoDu() << endl;
    file << tk.getLoaiTienTe() << endl;
    file.close();
    return true;
}

vector<LichSuGiaoDich> CongCuTapTin::TaiLichSuGiaoDich(const string& ID) {
    vector<LichSuGiaoDich> ds;
    string tenFile = "LichSu" + ID + ".txt";
    ifstream file(tenFile);
    if (!file) {
        return ds;
    }
    string dong;
    while (getline(file, dong)) {
        if (!dong.empty()) {
            LichSuGiaoDich gdMoi = LichSuGiaoDich::TaoTuChuoi(dong); // Tạo đối tượng gdMoi bằng hàm TạoTuChuoi
            ds.push_back(gdMoi);
        }
    }
    file.close();
    return ds;
}

//Thêm 1 giao dịch cho 1 tài khoản user 
bool CongCuTapTin::ThemLichSuGiaoDich(const string& ID, const LichSuGiaoDich& gd) {
    string tenFile = "LichSu" + ID + ".txt";
    ofstream file(tenFile, ios::app); //ios::app là chế độ ghi thêm dữ liệu thay vì ghi đè như mặc định, ở đây là ghi thêm 1 giao dịch trong 1 id 
    if (!file) {
        return false;
    }
    file << gd.ChuyenThanhChuoi() << endl;
    file.close();
    return true;
}