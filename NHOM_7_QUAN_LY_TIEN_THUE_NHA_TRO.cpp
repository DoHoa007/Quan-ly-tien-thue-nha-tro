// ============================================================
// CHU DE 20: QUAN LY TIEN THUE NHA TRO 
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <sstream>
#include <algorithm>
#include <cstdlib>

using namespace std;

// ============================================================
// PHAN 1: HAM NHAP DU LIEU (chong treo / lap vo han)
// Cach lam: doc ca dong bang getline, roi moi chuyen sang so.
// ============================================================

string nhapChuoiKhongRong(const string& thongBao) {
    string s;
    while (true) {
        cout << thongBao;
        if (!getline(cin, s)) exit(0);          // het du lieu nhap
        if (s.find_first_not_of(" \t\r") != string::npos) return s;
        cout << "Khong duoc de trong!\n";
    }
}

int nhapSoNguyen(const string& thongBao, int nho, int lon) {
    string dong;
    while (true) {
        cout << thongBao;
        if (!getline(cin, dong)) exit(0);
        stringstream ss(dong);
        int v;
        char thua;
        if ((ss >> v) && !(ss >> thua) && v >= nho && v <= lon) return v;
        cout << "Hay nhap so nguyen tu " << nho << " den " << lon << "!\n";
    }
}

string dinhDangTien(long long tien) {
    string s = to_string(tien);
    for (int i = (int)s.size() - 3; i > 0; i -= 3) s.insert(i, ".");
    return s + " VND";
}

// ============================================================
// PHAN 2: CAY KE THUA PHONG TRO + FACTORY
// PhongTro (truu tuong) -> PhongThuong -> PhongGacLung -> PhongKhepKin
// ============================================================

class PhongTro {
protected:
    string maPhong;
    long long giaThue;
public:
    PhongTro(const string& ma, long long gia) : maPhong(ma), giaThue(gia) {}
    virtual ~PhongTro() {}                       // huy ao: xoa dung lop con
    string getMaPhong() const { return maPhong; }
    long long getGiaThue() const { return giaThue; }
    virtual string getLoaiPhong() const = 0;     // ao thuan tuy
};

class PhongThuong : public PhongTro {
public:
    PhongThuong(const string& ma, long long gia) : PhongTro(ma, gia) {}
    virtual string getLoaiPhong() const { return "Phong thuong"; }
};

class PhongGacLung : public PhongThuong {
public:
    PhongGacLung(const string& ma, long long gia) : PhongThuong(ma, gia) {}
    virtual string getLoaiPhong() const { return "Phong gac lung"; }
};

class PhongKhepKin : public PhongGacLung {
public:
    PhongKhepKin(const string& ma, long long gia) : PhongGacLung(ma, gia) {}
    virtual string getLoaiPhong() const { return "Phong khep kin"; }
};

// Factory: tao dung loai phong theo lua chon, ben ngoai khong can biet lop con.
class PhongFactory {
public:
    static unique_ptr<PhongTro> taoPhong(int loai, const string& ma,
                                         long long gia) {
        if (loai == 1) return unique_ptr<PhongTro>(new PhongThuong(ma, gia));
        if (loai == 2) return unique_ptr<PhongTro>(new PhongGacLung(ma, gia));
        return unique_ptr<PhongTro>(new PhongKhepKin(ma, gia));
    }
};

// ============================================================
// PHAN 3: NGUOI THUE, HOP DONG THUE
// ============================================================

class NguoiThue {
private:
    string ma, hoTen;
public:
    NguoiThue() {}
    NguoiThue(const string& m, const string& ten) : ma(m), hoTen(ten) {}
    string getMa() const { return ma; }
    string getHoTen() const { return hoTen; }
};

class HopDongThue {
private:
    string maHopDong, maPhong;
    vector<string> dsMaNguoiThue;                // danh sach nguoi o ghep
public:
    HopDongThue(const string& hd, const string& p, const vector<string>& ds)
        : maHopDong(hd), maPhong(p), dsMaNguoiThue(ds) {}
    string getMaHopDong() const { return maHopDong; }
    string getMaPhong() const { return maPhong; }
    const vector<string>& getDanhSachNguoiThue() const { return dsMaNguoiThue; }
};

// ============================================================
// PHAN 4: CAY KE THUA KHOAN THU - DA HINH
// KhoanThu (truu tuong) -> TienPhong, TienDien, TienDichVu,
//                          TienNuoc -> TienNuocTheoDauNguoi / TienNuocTheoKhoi
// ============================================================

struct DuLieuHoaDon {                 // du lieu dau vao de tinh tien
    long long giaPhong;
    int soNguoi;
    int dienCu, dienMoi;
    int nuocCu, nuocMoi;
};

class KhoanThu {
public:
    virtual ~KhoanThu() {}
    virtual string getTen() const = 0;
    virtual long long tinhTien(const DuLieuHoaDon& d) const = 0;  // DA HINH
};

class TienPhong : public KhoanThu {
public:
    string getTen() const { return "Tien phong"; }
    long long tinhTien(const DuLieuHoaDon& d) const { return d.giaPhong; }
};

class TienDien : public KhoanThu {
public:
    string getTen() const { return "Tien dien (3.500/so)"; }
    long long tinhTien(const DuLieuHoaDon& d) const {
        return (long long)(d.dienMoi - d.dienCu) * 3500;
    }
};

class TienNuoc : public KhoanThu {               // lop trung gian (truu tuong)
protected:
    long long donGia;
public:
    TienNuoc(long long gia) : donGia(gia) {}
};

class TienNuocTheoDauNguoi : public TienNuoc {
public:
    TienNuocTheoDauNguoi() : TienNuoc(30000) {}
    string getTen() const { return "Tien nuoc (30.000/nguoi)"; }
    long long tinhTien(const DuLieuHoaDon& d) const {
        return d.soNguoi * donGia;
    }
};

class TienNuocTheoKhoi : public TienNuoc {
public:
    TienNuocTheoKhoi() : TienNuoc(8000) {}
    string getTen() const { return "Tien nuoc (8.000/khoi)"; }
    long long tinhTien(const DuLieuHoaDon& d) const {
        return (long long)(d.nuocMoi - d.nuocCu) * donGia;
    }
};

class TienDichVu : public KhoanThu {
public:
    string getTen() const { return "Dich vu (rac, internet, giu xe)"; }
    long long tinhTien(const DuLieuHoaDon& d) const {
        // rac 15.000/nguoi + internet 50.000/phong + giu xe 30.000/nguoi
        return 15000LL * d.soNguoi + 50000 + 30000LL * d.soNguoi;
    }
};

// ============================================================
// PHAN 5: HOA DON THANG - TEMPLATE METHOD
// lap() la KHUNG co dinh: kiem tra -> tinh khoan thu -> chia tien.
// Lop con chi viet lai buoc "tinhCacKhoanThu".
// ============================================================

class HoaDonThang {
protected:
    string maHoaDon, maPhong, thang;
    vector<string> dsMaNguoiThue;
    vector<pair<string, long long> > chiTiet;    // (ten khoan thu, so tien)
    vector<long long> tienMoiNguoi;
    long long tongTien;
    bool daThanhToan;

    virtual void tinhCacKhoanThu(const DuLieuHoaDon& d, int cachNuoc) = 0;

    // Chia du: tong = n*q + r -> r nguoi dau nop q+1, nguoi con lai nop q.
    void chiaTien() {
        int n = (int)dsMaNguoiThue.size();
        long long q = tongTien / n;
        long long r = tongTien % n;
        for (int i = 0; i < n; i++)
            tienMoiNguoi.push_back(q + (i < r ? 1 : 0));
    }

public:
    HoaDonThang(const string& hd, const string& p, const string& t,
                const vector<string>& ds)
        : maHoaDon(hd), maPhong(p), thang(t), dsMaNguoiThue(ds),
          tongTien(0), daThanhToan(false) {}
    virtual ~HoaDonThang() {}

    // TEMPLATE METHOD: khong ao, khong cho lop con doi thu tu cac buoc.
    bool lap(const DuLieuHoaDon& d, int cachNuoc) {
        if (d.dienMoi < d.dienCu || d.nuocMoi < d.nuocCu) return false;
        chiTiet.clear();
        tienMoiNguoi.clear();
        tongTien = 0;
        tinhCacKhoanThu(d, cachNuoc);   // buoc thay doi duoc
        chiaTien();                     // buoc co dinh
        return true;
    }

    string getMaHoaDon() const { return maHoaDon; }
    string getMaPhong() const { return maPhong; }
    string getThang() const { return thang; }
    long long getTongTien() const { return tongTien; }
    bool isDaThanhToan() const { return daThanhToan; }
    void thanhToan() { daThanhToan = true; }

    void hienThi() const {
        cout << "\nHOA DON " << maHoaDon << "\n" << string(52, '-') << "\n";
        for (size_t i = 0; i < chiTiet.size(); i++)
            cout << left << setw(32) << chiTiet[i].first << right << setw(20)
                 << dinhDangTien(chiTiet[i].second) << "\n";
        cout << string(52, '-') << "\n" << left << setw(32) << "TONG"
             << right << setw(20) << dinhDangTien(tongTien) << "\n";
        cout << "Chia cho " << dsMaNguoiThue.size() << " nguoi:\n";
        long long tong = 0;
        for (size_t i = 0; i < dsMaNguoiThue.size(); i++) {
            cout << "  " << left << setw(12) << dsMaNguoiThue[i] << right
                 << setw(20) << dinhDangTien(tienMoiNguoi[i]) << "\n";
            tong += tienMoiNguoi[i];
        }
        cout << "Tong da chia: " << dinhDangTien(tong)
             << (tong == tongTien ? " (khop hoa don)" : " (SAI LECH!)") << "\n";
    }
};

class HoaDonTieuChuan : public HoaDonThang {
protected:
    void tinhCacKhoanThu(const DuLieuHoaDon& d, int cachNuoc) {
        vector<unique_ptr<KhoanThu> > ds;
        ds.push_back(unique_ptr<KhoanThu>(new TienPhong()));
        ds.push_back(unique_ptr<KhoanThu>(new TienDien()));
        if (cachNuoc == 1)
            ds.push_back(unique_ptr<KhoanThu>(new TienNuocTheoDauNguoi()));
        else
            ds.push_back(unique_ptr<KhoanThu>(new TienNuocTheoKhoi()));
        ds.push_back(unique_ptr<KhoanThu>(new TienDichVu()));

        // Da hinh: chi goi tinhTien(), khong can if/switch do kieu.
        for (size_t i = 0; i < ds.size(); i++) {
            long long tien = ds[i]->tinhTien(d);
            chiTiet.push_back(make_pair(ds[i]->getTen(), tien));
            tongTien += tien;
        }
    }
public:
    HoaDonTieuChuan(const string& hd, const string& p, const string& t,
                    const vector<string>& ds)
        : HoaDonThang(hd, p, t, ds) {}
};

class QuanLyNhaTro {
private:
    map<string, unique_ptr<PhongTro> > dsPhong;
    map<string, NguoiThue> dsNguoiThue;
    vector<HopDongThue> dsHopDong;
    vector<unique_ptr<HoaDonThang> > dsHoaDon;
    map<string, pair<int, int> > chiSoCu;    // phong -> (dien, nuoc) ky truoc
    map<string, pair<int, int> > chiSoMoi;   // phong -> (dien, nuoc) ky nay

    // ----- ham ho tro -----
    const HopDongThue* timHopDong(const string& maPhong) const {
        for (size_t i = 0; i < dsHopDong.size(); i++)
            if (dsHopDong[i].getMaPhong() == maPhong) return &dsHopDong[i];
        return 0;
    }

public:
    // 1. Them phong
    void themPhong() {
        cout << "\n--- THEM PHONG ---\n";
        string ma = nhapChuoiKhongRong("Ma phong: ");
        if (dsPhong.count(ma)) { cout << "Loi: ma phong da ton tai!\n"; return; }
        cout << "1. Phong thuong  2. Phong gac lung  3. Phong khep kin\n";
        int loai = nhapSoNguyen("Chon loai (1-3): ", 1, 3);
        long long gia = nhapSoNguyen("Gia thue/thang (nghin dong): ", 1, 100000) * 1000LL;
        dsPhong[ma] = PhongFactory::taoPhong(loai, ma, gia);
        chiSoCu[ma] = make_pair(0, 0);
        cout << "Them phong thanh cong!\n";
    }

    // 2. Them nguoi thue
    void themNguoiThue() {
        cout << "\n--- THEM NGUOI THUE ---\n";
        string ma = nhapChuoiKhongRong("Ma nguoi thue: ");
        if (dsNguoiThue.count(ma)) { cout << "Loi: ma da ton tai!\n"; return; }
        string ten = nhapChuoiKhongRong("Ho ten: ");
        dsNguoiThue[ma] = NguoiThue(ma, ten);
        cout << "Them nguoi thue thanh cong!\n";
    }

    // 3. Lap hop dong
    void lapHopDong() {
        cout << "\n--- LAP HOP DONG ---\n";
        string maHD = nhapChuoiKhongRong("Ma hop dong: ");
        for (size_t i = 0; i < dsHopDong.size(); i++)
            if (dsHopDong[i].getMaHopDong() == maHD) {
                cout << "Loi: ma hop dong da ton tai!\n"; return;
            }
        string maPhong = nhapChuoiKhongRong("Ma phong: ");
        if (!dsPhong.count(maPhong)) { cout << "Loi: phong khong ton tai!\n"; return; }
        if (timHopDong(maPhong)) { cout << "Loi: phong da co nguoi thue!\n"; return; }

        int n = nhapSoNguyen("So nguoi o (1-10): ", 1, 10);
        vector<string> ds;
        for (int i = 1; i <= n; i++) {
            string ma = nhapChuoiKhongRong("Ma nguoi thue thu " + to_string(i) + ": ");
            if (!dsNguoiThue.count(ma)) {
                cout << "Loi: nguoi thue chua ton tai. Huy hop dong.\n"; return;
            }
            if (find(ds.begin(), ds.end(), ma) != ds.end()) {
                cout << "Loi: nhap trung nguoi thue. Huy hop dong.\n"; return;
            }
            ds.push_back(ma);
        }
        dsHopDong.push_back(HopDongThue(maHD, maPhong, ds));
        cout << "Lap hop dong thanh cong!\n";
    }

    // 4. Nhap chi so dien nuoc
    void nhapChiSoDienNuoc() {
        cout << "\n--- NHAP CHI SO DIEN NUOC ---\n";
        string maPhong = nhapChuoiKhongRong("Ma phong: ");
        if (!dsPhong.count(maPhong)) { cout << "Loi: phong khong ton tai!\n"; return; }
        if (!timHopDong(maPhong)) { cout << "Loi: phong chua co hop dong!\n"; return; }

        int dienCu = chiSoCu[maPhong].first, nuocCu = chiSoCu[maPhong].second;
        cout << "Chi so cu: dien " << dienCu << ", nuoc " << nuocCu << "\n";
        int dienMoi = nhapSoNguyen("Chi so dien moi: ", dienCu, 1000000);
        int nuocMoi = nhapSoNguyen("Chi so nuoc moi: ", nuocCu, 1000000);
        chiSoMoi[maPhong] = make_pair(dienMoi, nuocMoi);
        cout << "Da luu chi so moi!\n";
    }

    // 5. Lap hoa don thang
    void lapHoaDonThang() {
        cout << "\n--- LAP HOA DON THANG ---\n";
        string maPhong = nhapChuoiKhongRong("Ma phong: ");
        if (!dsPhong.count(maPhong)) { cout << "Loi: phong khong ton tai!\n"; return; }
        const HopDongThue* hd = timHopDong(maPhong);
        if (!hd) { cout << "Loi: phong chua co hop dong!\n"; return; }
        if (!chiSoMoi.count(maPhong)) {
            cout << "Loi: chua nhap chi so moi (chon chuc nang 4)!\n"; return;
        }
        string thang = nhapChuoiKhongRong("Thang (vi du 12/2026): ");
        string maHD = maPhong + "-" + thang;
        for (size_t i = 0; i < dsHoaDon.size(); i++)
            if (dsHoaDon[i]->getMaHoaDon() == maHD) {
                cout << "Loi: thang nay da co hoa don!\n"; return;
            }
        cout << "1. Nuoc theo dau nguoi  2. Nuoc theo khoi\n";
        int cachNuoc = nhapSoNguyen("Chon cach tinh nuoc (1-2): ", 1, 2);

        DuLieuHoaDon d;
        d.giaPhong = dsPhong[maPhong]->getGiaThue();
        d.soNguoi = (int)hd->getDanhSachNguoiThue().size();
        d.dienCu = chiSoCu[maPhong].first;
        d.nuocCu = chiSoCu[maPhong].second;
        d.dienMoi = chiSoMoi[maPhong].first;
        d.nuocMoi = chiSoMoi[maPhong].second;

        unique_ptr<HoaDonThang> hoaDon(new HoaDonTieuChuan(
            maHD, maPhong, thang, hd->getDanhSachNguoiThue()));
        if (!hoaDon->lap(d, cachNuoc)) { cout << "Loi: lap hoa don that bai!\n"; return; }

        hoaDon->hienThi();
        dsHoaDon.push_back(move(hoaDon));
        chiSoCu[maPhong] = chiSoMoi[maPhong];    // chot chi so
        chiSoMoi.erase(maPhong);
    }

    // 6. Danh sach phong no
    void danhSachPhongNo() const {
        cout << "\n--- DANH SACH PHONG NO ---\n";
        bool coNo = false;
        for (size_t i = 0; i < dsHoaDon.size(); i++) {
            if (dsHoaDon[i]->isDaThanhToan()) continue;
            cout << "Phong " << left << setw(8) << dsHoaDon[i]->getMaPhong()
                 << "Thang " << setw(10) << dsHoaDon[i]->getThang()
                 << "No " << dinhDangTien(dsHoaDon[i]->getTongTien()) << "\n";
            coNo = true;
        }
        if (!coNo) cout << "Khong co phong nao no.\n";
    }

    // 7. Thong ke thu theo thang
    void thongKeTheoThang() const {
        cout << "\n--- THONG KE THU THEO THANG ---\n";
        map<string, long long> daThu, chuaThu;
        for (size_t i = 0; i < dsHoaDon.size(); i++) {
            const HoaDonThang& h = *dsHoaDon[i];
            if (h.isDaThanhToan()) daThu[h.getThang()] += h.getTongTien();
            else chuaThu[h.getThang()] += h.getTongTien();
            daThu[h.getThang()] += 0;            // dam bao thang co trong map
            chuaThu[h.getThang()] += 0;
        }
        if (daThu.empty()) { cout << "Chua co hoa don nao.\n"; return; }
        cout << left << setw(10) << "Thang" << setw(20) << "Da thu" << "Chua thu\n";
        for (map<string, long long>::const_iterator it = daThu.begin();
             it != daThu.end(); ++it)
            cout << left << setw(10) << it->first << setw(20)
                 << dinhDangTien(it->second)
                 << dinhDangTien(chuaThu.find(it->first)->second) << "\n";
    }

    // 8. Thanh toan hoa don (de "phong no" co y nghia)
    void thanhToanHoaDon() {
        cout << "\n--- THANH TOAN HOA DON ---\n";
        string maHD = nhapChuoiKhongRong("Ma hoa don (MA_PHONG-THANG): ");
        for (size_t i = 0; i < dsHoaDon.size(); i++) {
            if (dsHoaDon[i]->getMaHoaDon() != maHD) continue;
            if (dsHoaDon[i]->isDaThanhToan()) {
                cout << "Hoa don nay da thanh toan roi!\n"; return;
            }
            dsHoaDon[i]->thanhToan();
            cout << "Thanh toan thanh cong!\n";
            return;
        }
        cout << "Loi: khong tim thay hoa don!\n";
    }

    // Menu lap den khi chon 0. Thoat; moi lua chon la mot ham rieng.
    void chay() {
        int chon;
        do {
            cout << "\n===== QUAN LY TIEN THUE NHA TRO =====\n"
                 << "1. Them phong\n2. Them nguoi thue\n3. Lap hop dong\n"
                 << "4. Nhap chi so dien nuoc\n5. Lap hoa don thang\n"
                 << "6. Danh sach phong no\n7. Thong ke thu theo thang\n"
                 << "8. Thanh toan hoa don\n0. Thoat\n";
            chon = nhapSoNguyen("Nhap lua chon: ", 0, 8);
            switch (chon) {
            case 1: themPhong(); break;
            case 2: themNguoiThue(); break;
            case 3: lapHopDong(); break;
            case 4: nhapChiSoDienNuoc(); break;
            case 5: lapHoaDonThang(); break;
            case 6: danhSachPhongNo(); break;
            case 7: thongKeTheoThang(); break;
            case 8: thanhToanHoaDon(); break;
            case 0: cout << "Tam biet!\n"; break;
            }
        } while (chon != 0);
    }
};

int main() {
    QuanLyNhaTro chuongTrinh;
    chuongTrinh.chay();
    return 0;
}
