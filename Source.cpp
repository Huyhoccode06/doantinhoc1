#include "Header.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

namespace {
    bool parseGiaDuong(const string& chuoiGia, int& giaOut) {
        string s = catKhoangTrangDauCuoi(chuoiGia);
        if (s.empty()) return false;

        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] < '0' || s[i] > '9') return false;
        }

        try {
            long long g = stoll(s);
            if (g <= 0 || g > 2000000000LL) return false;
            giaOut = static_cast<int>(g);
            return true;
        }
        catch (...) {
            return false;
        }
    }
} 

Node::Node(string m, SanPham s) : ma(move(m)), sp(move(s)), next(nullptr) {}

string chuanHoa(string s) {
    string kq;
    kq.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c + ('a' - 'A'));
        }
        if (c != ' ' && c != '\r' && c != '\n' && c != '\t') {
            kq += c;
        }
    }
    return kq;
}

string catKhoangTrangDauCuoi(const string& s) {
    int dau = 0;
    int cuoi = static_cast<int>(s.size()) - 1;

    while (dau <= cuoi &&
        (s[dau] == ' ' || s[dau] == '\t' || s[dau] == '\r' || s[dau] == '\n')) {
        ++dau;
    }
    while (cuoi >= dau &&
        (s[cuoi] == ' ' || s[cuoi] == '\t' || s[cuoi] == '\r' || s[cuoi] == '\n')) {
        --cuoi;
    }

    if (dau > cuoi) return "";
    return s.substr(dau, static_cast<size_t>(cuoi - dau + 1));
}

bool kiemTraMaHopLe(const string& ma) {
    string m = chuanHoa(ma);
    if (m.size() < 2) return false;

    for (size_t i = 0; i < m.size(); ++i) {
        char c = m[i];
        bool laChu = (c >= 'a' && c <= 'z');
        bool laSo = (c >= '0' && c <= '9');
        if (!laChu && !laSo) return false;
    }
    return true;
}

BangBam::BangBam(int kt) {
    kichThuoc = (kt > 0) ? kt : 151;
    soLuong = 0;
    bang.assign(static_cast<size_t>(kichThuoc), nullptr);
}

BangBam::~BangBam() {
    giaiPhong();
}

void BangBam::giaiPhong() {
    for (int i = 0; i < kichThuoc; ++i) {
        Node* p = bang[static_cast<size_t>(i)];
        while (p != nullptr) {
            Node* tiep = p->next;
            delete p;
            p = tiep;
        }
        bang[static_cast<size_t>(i)] = nullptr;
    }
    soLuong = 0;
}

int BangBam::hamBam(const string& ma, int mod) const {
    if (mod <= 0) return 0;
    long long h = 0;
    for (size_t i = 0; i < ma.size(); ++i) {
        h = (h * 31LL + static_cast<unsigned char>(ma[i])) % mod;
    }
    return static_cast<int>(h % mod);
}

void BangBam::rehash() {
    int ktMoi = kichThuoc * 2 + 1;
    vector<Node*> bangMoi(static_cast<size_t>(ktMoi), nullptr);

    for (int i = 0; i < kichThuoc; ++i) {
        Node* p = bang[static_cast<size_t>(i)];
        while (p != nullptr) {
            Node* tiep = p->next;
            int idx = hamBam(p->ma, ktMoi);
            p->next = bangMoi[static_cast<size_t>(idx)];
            bangMoi[static_cast<size_t>(idx)] = p;
            p = tiep;
        }
    }

    bang.swap(bangMoi);
    kichThuoc = ktMoi;
}

int BangBam::getKichThuoc() const {
    return kichThuoc;
}

int BangBam::getSoLuong() const {
    return soLuong;
}

double BangBam::getHeSoTai() const {
    return (kichThuoc > 0) ? static_cast<double>(soLuong) / kichThuoc : 0.0;
}
int BangBam::layChiSoBucket(string ma) const {
    ma = chuanHoa(ma);
    if (!kiemTraMaHopLe(ma) || kichThuoc <= 0) return -1;
    return hamBam(ma, kichThuoc);
}
bool BangBam::themSanPham(string ma, SanPham sp, bool hienThongBao) {
    ma = chuanHoa(ma);
    sp.ten = catKhoangTrangDauCuoi(sp.ten);

    if (!kiemTraMaHopLe(ma) || sp.ten.empty() || sp.gia <= 0) {
        if (hienThongBao) {
            cout << "[Khong hop le] Du lieu them chua dung dinh dang.\n";
            cout << "  -> Vi du mau: Ma = SP101 | Ten = Nuoc cam ep 330ml | Gia = 12000\n";
        }
        return false;
    }

    int idxCheck = hamBam(ma, kichThuoc);
    Node* check = bang[static_cast<size_t>(idxCheck)];
    while (check != nullptr) {
        if (check->ma == ma) {
            if (hienThongBao) {
                cout << "[Loi] Ma '" << ma << "' da ton tai! Hay chon chuc nang Sua neu muon doi.\n";
            }
            return false;
        }
        check = check->next;
    }

    bool daRehash = false;
    int soLuongTruoc = soLuong;
    if (static_cast<double>(soLuong + 1) / kichThuoc > 0.7) {
        rehash();
        daRehash = true;
    }

    int idx = hamBam(ma, kichThuoc);
    Node* moi = new Node(ma, sp);
    moi->next = bang[static_cast<size_t>(idx)];
    bang[static_cast<size_t>(idx)] = moi;
    ++soLuong;

    if (hienThongBao) {
        cout << "[OK] Da them san pham '" << ma << "' (" << sp.ten << " - " << sp.gia << "d) -> nam o bucket[" << idx << "].\n";
        if (daRehash) {
            cout << "     Bang bam da rehash len kich thuoc " << kichThuoc << " truoc khi chen.\n";
        }
        cout << "     So luong cap nhat: " << soLuongTruoc << " + 1 = " << soLuong << " san pham.\n";
    }
    return true;
}

SanPham* BangBam::timSanPham(string ma) {
    ma = chuanHoa(ma);
    if (!kiemTraMaHopLe(ma)) return nullptr;

    int idx = hamBam(ma, kichThuoc);
    Node* p = bang[static_cast<size_t>(idx)];
    while (p != nullptr) {
        if (p->ma == ma) return &(p->sp);
        p = p->next;
    }
    return nullptr;
}

const SanPham* BangBam::timSanPham(string ma) const {
    ma = chuanHoa(ma);
    if (!kiemTraMaHopLe(ma)) return nullptr;

    int idx = hamBam(ma, kichThuoc);
    const Node* p = bang[static_cast<size_t>(idx)];
    while (p != nullptr) {
        if (p->ma == ma) return &(p->sp);
        p = p->next;
    }
    return nullptr;
}

bool BangBam::capNhatSanPham(string ma, SanPham spMoi) {
    ma = chuanHoa(ma);
    spMoi.ten = catKhoangTrangDauCuoi(spMoi.ten);

    if (!kiemTraMaHopLe(ma) || spMoi.ten.empty() || spMoi.gia <= 0) {
        cout << "[Khong hop le] Thong tin sua chua dung.\n";
        cout << "  -> Vi du mau: Ma = SP003 | Ten moi = Gao ST25 tui 5kg | Gia moi = 140000\n";
        return false;
    }

    SanPham* kq = timSanPham(ma);
    if (kq == nullptr) {
        cout << "[Loi] Khong tim thay ma '" << ma << "' de sua.\n";
        cout << "  -> Vi du mau ma hop le: SP001, SP003, SP010\n";
        return false;
    }

    *kq = spMoi;
    cout << "[OK] Da sua san pham '" << ma << "' -> " << kq->ten << " - " << kq->gia << "d.\n";
    inTongSoLuong("sau khi sua");
    return true;
}

bool BangBam::xoaSanPham(string ma) {
    ma = chuanHoa(ma);
    if (!kiemTraMaHopLe(ma)) {
        cout << "[Khong hop le] Ma san pham can xoa khong dung dinh dang.\n";
        cout << "  -> Vi du mau: SP005 hoac sp005\n";
        return false;
    }

    int idx = hamBam(ma, kichThuoc);
    Node* p = bang[static_cast<size_t>(idx)];
    Node* truoc = nullptr;

    while (p != nullptr) {
        if (p->ma == ma) {
            int soLuongTruoc = soLuong;
            string tenDaXoa = p->sp.ten;
            if (truoc == nullptr) {
                bang[static_cast<size_t>(idx)] = p->next;
            }
            else {
                truoc->next = p->next;
            }
            delete p;
            --soLuong;

            cout << "[OK] Da xoa san pham '" << ma << "' (" << tenDaXoa << ").\n";
            cout << "     So luong cap nhat: " << soLuongTruoc << " - 1 = " << soLuong << " san pham.\n";
            return true;
        }
        truoc = p;
        p = p->next;
    }

    cout << "[Loi] Khong tim thay ma '" << ma << "' de xoa.\n";
    cout << "  -> Vi du mau ma hop le: SP001, SP002, SP003\n";
    return false;
}

bool BangBam::docTuFile(const string& tenFile) {
    ifstream fin(tenFile.c_str(), ios::binary);
    if (!fin.is_open()) {
        cout << "[Loi] Khong mo duoc file: " << tenFile << "\n";
        return false;
    }

    string dong;
    int dem = 0;
    while (getline(fin, dong)) {
        dong = catKhoangTrangDauCuoi(dong);
        if (dong.empty()) continue;

        stringstream ss(dong);
        string ma, ten, giaStr;
        if (getline(ss, ma, '|') && getline(ss, ten, '|') && getline(ss, giaStr)) {
            ma = chuanHoa(ma);
            ten = catKhoangTrangDauCuoi(ten);
            int gia = 0;
            if (!ma.empty() && !ten.empty() && parseGiaDuong(giaStr, gia)) {
                if (themSanPham(ma, { ten, gia }, false)) {
                    ++dem;
                }
            }
        }
    }
    fin.close();
    cout << "[OK] Da doc " << dem << " san pham tu '" << tenFile << "' vao HashTable.\n";
    return true;
}

bool BangBam::xuatRaFile(const string& tenFile) const {
    ofstream fout(tenFile.c_str());
    if (!fout.is_open()) {
        cout << "[Loi] Khong ghi duoc file: " << tenFile << "\n";
        return false;
    }

    int dem = 0;
    for (int i = 0; i < kichThuoc; ++i) {
        const Node* p = bang[static_cast<size_t>(i)];
        while (p != nullptr) {
            fout << p->ma << "|" << p->sp.ten << "|" << p->sp.gia << "\n";
            ++dem;
            p = p->next;
        }
    }
    fout.close();
    cout << "[OK] Da luu " << dem << " san pham ra file '" << tenFile << "'.\n";
    return true;
}

void BangBam::inCacBucket(bool chiInCoDuLieu, bool hienChiTietSP, int gioiHanDong) const {
    cout << "\n HASH TABLE (soLuong = " << soLuong
        << ", kichThuoc = " << kichThuoc
        << ", loadFactor = " << getHeSoTai() << ") \n";

    int daIn = 0;
    for (int i = 0; i < kichThuoc; ++i) {
        const Node* p = bang[static_cast<size_t>(i)];
        if (p == nullptr && chiInCoDuLieu) continue;

        if (gioiHanDong >= 0 && daIn >= gioiHanDong) {
            cout << "... (con nua, truyen gioiHanDong lon hon de xem het)\n";
            break;
        }

        cout << "bucket[" << i << "]: ";
        if (p == nullptr) {
            cout << "(trong)";
        }
        else {
            bool dau = true;
            while (p != nullptr) {
                if (!dau) cout << ", ";
                if (hienChiTietSP) {
                    cout << p->ma << " [" << p->sp.ten << " - " << p->sp.gia << "d]";
                }
                else {
                    cout << p->ma;
                }
                dau = false;
                p = p->next;
            }
        }
        cout << "\n";
        ++daIn;
    }
}

void BangBam::inTongSoLuong(const string& ghiChu) const {
    cout << "[Tong ket";
    if (!ghiChu.empty()) cout << " - " << ghiChu;
    cout << "] Hien co: " << soLuong << " san pham.\n";
}

void BangBam::inThongKe() const {
    int bucketCoDuLieu = 0;
    int bucketTrong = 0;
    int chuoiDaiNhat = 0;
    long long tongGiaTri = 0;
    int giaMin = 0;
    int giaMax = 0;
    string maGiaMin, tenGiaMin;
    string maGiaMax, tenGiaMax;
    bool daCoSanPham = false;

    for (int i = 0; i < kichThuoc; ++i) {
        int doDaiChuoi = 0;
        const Node* p = bang[static_cast<size_t>(i)];
        while (p != nullptr) {
            ++doDaiChuoi;
            tongGiaTri += p->sp.gia;
            if (!daCoSanPham || p->sp.gia < giaMin) {
                giaMin = p->sp.gia;
                maGiaMin = p->ma;
                tenGiaMin = p->sp.ten;
            }
            if (!daCoSanPham || p->sp.gia > giaMax) {
                giaMax = p->sp.gia;
                maGiaMax = p->ma;
                tenGiaMax = p->sp.ten;
            }
            daCoSanPham = true;
            p = p->next;
        }

        if (doDaiChuoi > 0) {
            ++bucketCoDuLieu;
            if (doDaiChuoi > chuoiDaiNhat) {
                chuoiDaiNhat = doDaiChuoi;
            }
        }
        else {
            ++bucketTrong;
        }
    }

    double giaTrungBinh = (soLuong > 0) ? static_cast<double>(tongGiaTri) / soLuong : 0.0;

    cout << "\n--- THONG KE BANG BAM & SAN PHAM ---\n";
    cout << "- Tong so san pham : " << soLuong << "\n";
    cout << "- Kich thuoc bang  : " << kichThuoc << "\n";
    cout << "- He so tai        : " << getHeSoTai() << " (nguong rehash: > 0.7)\n";
    cout << "- Bucket co du lieu: " << bucketCoDuLieu << " | Bucket trong: " << bucketTrong << "\n";
    cout << "- Chuoi dai nhat   : " << chuoiDaiNhat << " node\n";
    cout << "- Tong gia don vi  : " << tongGiaTri << "d\n";
    cout << "- Gia trung binh   : " << giaTrungBinh << "d\n";

    if (daCoSanPham) {
        cout << "- Gia thap nhat    : " << giaMin << "d (" << maGiaMin << " - " << tenGiaMin << ")\n";
        cout << "- Gia cao nhat     : " << giaMax << "d (" << maGiaMax << " - " << tenGiaMax << ")\n";
    }
    else {
        cout << "- Gia thap nhat    : (chua co du lieu)\n";
        cout << "- Gia cao nhat     : (chua co du lieu)\n";
    }
}