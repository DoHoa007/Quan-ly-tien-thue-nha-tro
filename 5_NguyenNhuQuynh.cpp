// ==========================================================
// PHAN CUA NGUYEN NHU QUYNH - Xu ly ngoai le, Menu & Thong ke
// Code: nhapChuoiKhongRong, nhapSoNguyen, dinhDangTien, vong lap menu chinh,
//       menu 6. Danh sach phong no, 7. Thong ke thu theo thang,
//       (+ 8. Thanh toan hoa don de du lieu "no" co y nghia), ham main().
// ==========================================================

// [A] Dat SAU #include cua Hoa, TRUOC PhongTro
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

// [B] Dat trong phan public cua class QuanLyNhaTro (sau ham cua Lan)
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

// [C] Ham chay() (menu) la ham cuoi cua class, ket thuc class bang "};"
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

// [D] Cuoi file
int main() {
    QuanLyNhaTro chuongTrinh;
    chuongTrinh.chay();
    return 0;
}
