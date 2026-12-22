#ifndef HEADER_H
#define HEADER_H

#include <string>
#include <vector>

struct SanPham {
    std::string ten;
    int gia;
};

struct Node {
    std::string ma;
    SanPham sp;
    Node* next;

    Node(std::string m, SanPham s);
};

std::string chuanHoa(std::string s);
std::string catKhoangTrangDauCuoi(const std::string& s);
bool kiemTraMaHopLe(const std::string& ma);

class BangBam {
private:
    int kichThuoc;
    int soLuong;
    std::vector<Node*> bang;

    void giaiPhong();
    int hamBam(const std::string& ma, int mod) const;
    void rehash();

public:
    explicit BangBam(int kt = 151);
    ~BangBam();

    BangBam(const BangBam&) = delete;
    BangBam& operator=(const BangBam&) = delete;

    int getKichThuoc() const;
    int getSoLuong() const;
    double getHeSoTai() const;
    int layChiSoBucket(std::string ma) const;

    bool themSanPham(std::string ma, SanPham sp, bool hienThongBao = true);
    SanPham* timSanPham(std::string ma);
    const SanPham* timSanPham(std::string ma) const;
    bool capNhatSanPham(std::string ma, SanPham spMoi);
    bool xoaSanPham(std::string ma);

    bool docTuFile(const std::string& tenFile);
    bool xuatRaFile(const std::string& tenFile) const;

    void inCacBucket(bool chiInCoDuLieu = true, bool hienChiTietSP = true, int gioiHanDong = 200) const;
    void inTongSoLuong(const std::string& ghiChu = "") const;
    void inThongKe() const;
};

#endif