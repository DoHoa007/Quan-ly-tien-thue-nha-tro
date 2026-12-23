// ==========================================
// Sinh vien: Bui Duc Tai
// Ma sinh vien: 237140210051
// Nhiem vu: Quan ly cac khoan thu
// va nhap chi so dien, nuoc
// ==========================================

// >>> BAT DAU doan [A] (tai)

// Luu thong tin can thiet de tinh hoa don
struct DuLieuHoaDon {
    long long giaPhong;    // Gia thue phong
    int soNguoi;           // So nguoi trong phong
    int dienCu, dienMoi;   // Chi so dien cu va moi
    int nuocCu, nuocMoi;   // Chi so nuoc cu va moi
};

// KhoanThu la lop cha cua cac loai tien.
// Moi loai tien co cach tinh rieng thong qua ham tinhTien().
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

// <<< KET THUC doan [A]

// [B] Dat Trong phan public cua class QuanLyNhaTro, sau ham cua Linh (menu 4)
// >>> BAT DAU doan [B] (tai)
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

// <<< KET THUC doan [B]
