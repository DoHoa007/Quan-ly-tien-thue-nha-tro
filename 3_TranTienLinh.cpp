// ==========================================================
// PHAN CUA TRAN TIEN LINH - Nguoi thue & hop dong
// Code: NguoiThue, HopDongThue, ham ho tro timHopDong()/dangOPhongKhac(); menu 2. Them nguoi thue, menu 3. Lap hop dong.
// Cac muc ghep vao file chung THEO THU TU DANH SO [A] [B] [C] (xem tach_code/ghep.py).
// ==========================================================

// [A] Dat SAU phan PhongTro cua Hoa, TRUOC KhoanThu cua Tai (NguoiThue, HopDongThue)
// >>> BAT DAU doan [A] (linh)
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

// <<< KET THUC doan [A]

// [B] Dat Trong phan PRIVATE cua class QuanLyNhaTro, ngay duoi cac bien du lieu cua Hoa (ham ho tro)
// >>> BAT DAU doan [B] (linh)
    // ----- ham ho tro -----
    const HopDongThue* timHopDong(const string& maPhong) const {
        for (size_t i = 0; i < dsHopDong.size(); i++)
            if (dsHopDong[i].getMaPhong() == maPhong) return &dsHopDong[i];
        return 0;
    }

    // Nguoi thue da co trong hop dong nao chua? (moi nguoi chi o mot phong)
    bool dangOPhongKhac(const string& maNguoi) const {
        for (size_t i = 0; i < dsHopDong.size(); i++) {
            const vector<string>& ds = dsHopDong[i].getDanhSachNguoiThue();
            if (find(ds.begin(), ds.end(), maNguoi) != ds.end()) return true;
        }
        return false;
    }

// <<< KET THUC doan [B]

// [C] Dat Trong phan public cua class QuanLyNhaTro, sau ham cua Hoa (menu 2, 3)
// >>> BAT DAU doan [C] (linh)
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
            if (dangOPhongKhac(ma)) {
                cout << "Loi: nguoi thue dang o phong khac. Huy hop dong.\n"; return;
            }
            ds.push_back(ma);
        }
        dsHopDong.push_back(HopDongThue(maHD, maPhong, ds));
        cout << "Lap hop dong thanh cong!\n";
    }

// <<< KET THUC doan [C]
