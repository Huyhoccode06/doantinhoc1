#include "Header.h"
#include <iostream>
#include <string>

using namespace std;

namespace {
    bool docDongAnToan(const string& loiChao, string& out) {
        cout << loiChao;
        if (!getline(cin, out)) {
            cout << "\n[Thong bao] Luong nhap ket thuc hoac gap loi.\n";
            return false;
        }
        return true;
    }

    bool nhapLuaChonMenu(int& chonOut) {
        string dong;
        if (!getline(cin, dong)) {
            chonOut = 0;
            return true;
        }
        dong = catKhoangTrangDauCuoi(dong);
        if (dong.empty()) return false;

        for (size_t i = 0; i < dong.size(); ++i) {
            if (dong[i] < '0' || dong[i] > '9') return false;
        }

        try {
            long long val = stoll(dong);
            if (val < 0 || val > 1000000LL) return false;
            chonOut = static_cast<int>(val);
            return true;
        }
        catch (...) {
            return false;
        }
    }

    bool nhapGiaHopLe(int& giaOut) {
        string chuoiGia;
        if (!getline(cin, chuoiGia)) return false;
        chuoiGia = catKhoangTrangDauCuoi(chuoiGia);
        if (chuoiGia.empty()) return false;

        for (size_t i = 0; i < chuoiGia.size(); ++i) {
            if (chuoiGia[i] < '0' || chuoiGia[i] > '9') return false;
        }

        try {
            long long g = stoll(chuoiGia);
            if (g <= 0 || g > 2000000000LL) return false;
            giaOut = static_cast<int>(g);
            return true;
        }
        catch (...) {
            return false;
        }
    }

    void inMenu() {
        cout << "\n================ MENU QUAN LY SAN PHAM ================\n";
        cout << "1. Hien thi table (cac bucket)\n";
        cout << "2. Them san pham\n";
        cout << "3. Tim kiem san pham theo ma\n";
        cout << "4. Sua san pham theo ma\n";
        cout << "5. Xoa san pham theo ma\n";
        cout << "6. Luu danh sach ra file (sanpham_xuat.txt)\n";
        cout << "7. Thong ke\n";
        cout << "0. Thoat\n";
        cout << "=========================================================\n";
        cout << "Nhap lua chon (0-7): ";
    }

    void chucNangHienThiTable(const BangBam& bb) {
        cout << "\n--- HIEN THI HASH TABLE ---\n";
        bb.inTongSoLuong("hien tai");
        bb.inCacBucket(true, true, bb.getKichThuoc());
    }

    void chucNangThem(BangBam& bb) {
        cout << "\n--- THEM SAN PHAM ---\n";
        string ma;
        if (!docDongAnToan("Nhap ma san pham moi (VD: SP101): ", ma)) return;

        if (!kiemTraMaHopLe(ma)) {
            cout << "[Khong hop le] Ma san pham khong dung dinh dang.\n";
            cout << "  -> Vi du mau: Ma = SP101 | Ten = Sua chua nha dam 140g | Gia = 8500\n";
            bb.inTongSoLuong("sau thao tac them");
            return;
        }

        string ten;
        if (!docDongAnToan("Nhap ten san pham (VD: Sua chua nha dam 140g): ", ten)) return;
        ten = catKhoangTrangDauCuoi(ten);
        if (ten.empty()) {
            cout << "[Khong hop le] Ten san pham khong duoc de trong.\n";
            cout << "  -> Vi du mau: Ten = Sua chua nha dam 140g\n";
            bb.inTongSoLuong("sau thao tac them");
            return;
        }

        cout << "Nhap gia san pham (> 0, VD: 8500): ";
        int gia = 0;
        if (!nhapGiaHopLe(gia)) {
            cout << "[Khong hop le] Gia phai la so nguyen duong.\n";
            cout << "  -> Vi du mau: Gia = 8500\n";
            bb.inTongSoLuong("sau thao tac them");
            return;
        }

        bb.themSanPham(ma, { ten, gia }, true);
    }

    void chucNangTimKiem(const BangBam& bb) {
        cout << "\n--- TIM KIEM SAN PHAM ---\n";
        string ma;
        if (!docDongAnToan("Nhap ma san pham can tim (VD: SP001 hoac sp003): ", ma)) return;

        if (!kiemTraMaHopLe(ma)) {
            cout << "[Khong hop le] Ma nhap khong dung dinh dang.\n";
            cout << "  -> Vi du mau hop le: SP001, SP015, SP100\n";
            bb.inTongSoLuong("tim kiem");
            return;
        }

        const SanPham* sp = bb.timSanPham(ma);
        if (sp == nullptr) {
            cout << "[Khong tim thay] Khong co san pham nao mang ma '" << chuanHoa(ma) << "'.\n";
            cout << "  -> Vi du mau ma co trong danh sach: SP001, SP002, SP003\n";
        }
        else {
            int idx = bb.layChiSoBucket(ma);
            cout << "[Tim thay] Ma: " << chuanHoa(ma)
                << " | Ten: " << sp->ten
                << " | Gia: " << sp->gia << "d"
                << " | Bucket: [" << idx << "]\n";
        }
        bb.inTongSoLuong("tim kiem");
    }

    void chucNangSua(BangBam& bb) {
        cout << "\n--- SUA SAN PHAM ---\n";
        string ma;
        if (!docDongAnToan("Nhap ma san pham can sua (VD: SP003): ", ma)) return;

        if (!kiemTraMaHopLe(ma)) {
            cout << "[Khong hop le] Ma san pham khong dung dinh dang.\n";
            cout << "  -> Vi du mau: Ma = SP003 | Ten moi = Gao ST25 cao cap | Gia moi = 145000\n";
            bb.inTongSoLuong("sau thao tac sua");
            return;
        }

        if (bb.timSanPham(ma) == nullptr) {
            cout << "[Khong hop le] Ma '" << chuanHoa(ma) << "' khong ton tai trong bang bam.\n";
            cout << "  -> Vi du mau ma co san: SP001, SP003, SP010\n";
            bb.inTongSoLuong("sau thao tac sua");
            return;
        }

        string tenMoi;
        if (!docDongAnToan("Nhap ten san pham moi (VD: Gao ST25 cao cap): ", tenMoi)) return;
        tenMoi = catKhoangTrangDauCuoi(tenMoi);

        cout << "Nhap gia san pham moi (> 0, VD: 145000): ";
        int giaMoi = 0;
        if (!nhapGiaHopLe(giaMoi)) {
            cout << "[Khong hop le] Gia moi phai la so nguyen duong.\n";
            cout << "  -> Vi du mau: Gia moi = 145000\n";
            bb.inTongSoLuong("sau thao tac sua");
            return;
        }

        bb.capNhatSanPham(ma, { tenMoi, giaMoi });
    }

    void chucNangXoa(BangBam& bb) {
        cout << "\n--- XOA SAN PHAM ---\n";
        string ma;
        if (!docDongAnToan("Nhap ma san pham can xoa (VD: SP005): ", ma)) return;
        bb.xoaSanPham(ma);
    }

    void chucNangLuu(const BangBam& bb) {
        cout << "\n--- LUU DANH SACH RA FILE ---\n";
        bb.xuatRaFile("sanpham_xuat.txt");
    }

    void chucNangThongKe(const BangBam& bb) {
        bb.inThongKe();
    }

    void hoiLuuTruocKhiThoat(const BangBam& bb) {
        string traLoi;
        if (!docDongAnToan("Ban co muon luu ra 'sanpham_xuat.txt' truoc khi thoat? (y/n): ", traLoi)) {
            return;
        }
        traLoi = chuanHoa(traLoi);
        if (traLoi == "y" || traLoi == "yes") {
            bb.xuatRaFile("sanpham_xuat.txt");
        }
    }
}
int main() {
    BangBam bb(151);
    if (!bb.docTuFile("sanpham.txt")) {
        cout << "[Luu y] Khong doc duoc 'sanpham.txt'. Van khoi tao bang bam rong de ban thao tac.\n";
    }
    else {
        bb.inTongSoLuong("sau khi doc file");
    }

    bool dangChay = true;
    while (dangChay) {
        inMenu();
        int luaChon = -1;
        if (!nhapLuaChonMenu(luaChon)) {
            cout << "[Khong hop le] Vui long nhap so tu 0 den 7.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            chucNangHienThiTable(bb);
            break;
        case 2:
            chucNangThem(bb);
            break;
        case 3:
            chucNangTimKiem(bb);
            break;
        case 4:
            chucNangSua(bb);
            break;
        case 5:
            chucNangXoa(bb);
            break;
        case 6:
            chucNangLuu(bb);
            break;
        case 7:
            chucNangThongKe(bb);
            break;
        case 0:
            hoiLuuTruocKhiThoat(bb);
            dangChay = false;
            cout << "Da thoat chuong trinh.\n";
            break;
        default:
            cout << "[Khong hop le] Chuc nang " << luaChon << " khong ton tai. Hay chon tu 0 den 7.\n";
            break;
        }
    }

    return 0;
}