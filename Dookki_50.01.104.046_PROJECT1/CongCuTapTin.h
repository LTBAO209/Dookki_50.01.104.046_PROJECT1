#pragma once
#include <vector>
#include <string>
#include "Admin.h"
#include "Thetu.h"
#include "TaikhoanUser.h"
#include "LichSuGiaoDich.h"
using namespace std;

class CongCuTapTin {
public:
    static vector<Admin> TaiAdmin(const string& tenFile);
    static bool LuuAdmin(const vector<Admin>& ds, const string& tenFile);
    static vector<Thetu> TaiTheTu(const string& tenFile);
    static bool LuuTheTu(const vector<Thetu>& ds, const std::string& tenFile);

    static TaikhoanUser TaiUser(const string& ID); //Vì mỗi file [ID].txt chỉ lưu thông tin của 1 user nên không dùng vector 
    static bool LuuUser(const TaikhoanUser& tk);
    static vector<LichSuGiaoDich> TaiLichSuGiaoDich(const string& ID); //Vì 1 user có nhiều giao dịch nên dùng vector 
    static bool ThemLichSuGiaoDich(const string& ID, const LichSuGiaoDich& gd);
};