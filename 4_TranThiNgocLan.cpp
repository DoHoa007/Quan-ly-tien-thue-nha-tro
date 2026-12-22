// ==========================================================
// PHAN CUA TRAN THI NGOC LAN - Hoa don thang & phan bo phan du
// Code: HoaDonThang (Template Method lap(), chiaTien()), HoaDonTieuChuan; menu 5. Lap hoa don thang.
// Cac muc ghep vao file chung THEO THU TU DANH SO [A] [B] [C] (xem tach_code/ghep.py).
// ==========================================================

// [A] Dat SAU phan KhoanThu cua Tai, TRUOC class QuanLyNhaTro (HoaDonThang, HoaDonTieuChuan)
// >>> BAT DAU doan [A] (lan)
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

// <<< KET THUC doan [A]

// [B] Dat Trong phan public cua class QuanLyNhaTro, sau ham cua Tai (menu 5)
// >>> BAT DAU doan [B] (lan)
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
        string thang = nhapChuoiKhongRong("Thang (MM/YYYY, vi du 12/2026): ");
        while (!thangHopLe(thang)) {
            cout << "Thang phai co dang MM/YYYY (vi du 12/2026)!\n";
            thang = nhapChuoiKhongRong("Thang (MM/YYYY, vi du 12/2026): ");
        }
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

// <<< KET THUC doan [B]
