/* ===========================================================
   DE 03: QUAN LY HANG HOA CUA HANG TAP HOA
   =========================================================== */
#include <stdio.h>
#include <string.h>

#define MAX 100

/* Thong tin 1 mat hang trong cua hang */
typedef struct {
    char maHang[10], tenHang[40], donVi[10];
    long giaNhap, giaBan;   /* gia nhap vao, gia ban ra */
    int soLuongTon, daBan;  /* so luong con trong kho, so luong da ban duoc */
} MatHang;

void themMatHang(MatHang ds[], int *n);                 /* them mat hang moi vao danh sach */
MatHang *timMatHang(MatHang ds[], int n, const char *ma); /* tim mat hang theo ma, tra NULL neu khong co */
void nhapThemHang(MatHang ds[], int n);                 /* nhap them hang vao kho (cong don) */
int banHang(MatHang *mh, int soLuong);                  /* ban hang, tra 1 neu thanh cong, 0 neu thieu hang */
void hienThiDS(MatHang ds[], int n);                    /* in bang toan bo danh sach hang */
void lietKeSapHet(MatHang ds[], int n);                 /* liet ke hang co ton kho < 5 */
void tongKhoLoiNhuan(MatHang ds[], int n);              /* tinh tong gia tri ton kho va loi nhuan da thu */
void swap(MatHang *a, MatHang *b);                      /* hoan doi 2 mat hang qua con tro */
void sapXepTen(MatHang ds[], int n);                    /* sap xep tang dan theo ten (A-Z) */
void sapXepBan(MatHang ds[], int n);                    /* sap xep giam dan theo so luong da ban */
void formatTien(long so, char *out);                    /* doi so tien thanh chuoi co dau cham ngan cach */

int main(void) {
    MatHang ds[MAX]; /* danh sach mat hang, toi da MAX phan tu */
    int n = 0, chon; /* n = so mat hang hien co */

    do {
        /* In menu chinh, cho nguoi dung chon chuc nang */
        printf("\n+-------------------------------------------+\n"
               "|      QUAN LY CUA HANG TAP HOA              |\n"
               "+-------------------------------------------+\n"
               "| 1.ThemHang 2.NhapThem 3.BanHang            |\n"
               "| 4.DanhSach 5.TonKho/LoiNhuan 6.SapXep      |\n"
               "| 0.Thoat                                    |\n"
               "+-------------------------------------------+\n"
               " >> Chon: ");
        /* Doc lua chon; neu nguoi dung go chu/khong hop le thi "don rac" bo dem va bao sai */
        if (scanf("%d", &chon) != 1) { while (getchar() != '\n'); chon = -1; }

        switch (chon) {
        case 1: themMatHang(ds, &n); break;   /* them mat hang moi */
        case 2: nhapThemHang(ds, n); break;   /* nhap them hang vao kho */
        case 3: { /* Ban hang: nhap ma + so luong, kiem tra ton kho roi tru di */
            char ma[10]; int sl;
            printf(" Ma hang: "); scanf("%9s", ma);
            printf(" So luong ban: "); scanf("%d", &sl);
            MatHang *mh = timMatHang(ds, n, ma);
            if (!mh) { printf("  Khong tim thay!\n"); break; }
            if (banHang(mh, sl)) {
                /* Ban thanh cong -> tinh tien khach phai tra = so luong * gia ban */
                char t[32]; formatTien((long)sl * mh->giaBan, t);
                printf("  Khach tra: %sd\n", t);
            } else
                printf("  Khong du hang, con %d %s\n", mh->soLuongTon, mh->donVi);
            break;
        }
        case 4: hienThiDS(ds, n); lietKeSapHet(ds, n); break; /* in danh sach + hang sap het */
        case 5: tongKhoLoiNhuan(ds, n); break;                /* thong ke ton kho & loi nhuan */
        case 6: { /* Sap xep theo lua chon cua nguoi dung */
            int c;
            printf(" 1.TenA-Z  2.BanGiamDan: "); scanf("%d", &c);
            c == 1 ? sapXepTen(ds, n) : sapXepBan(ds, n);
            printf("  [OK] Da sap xep.\n");
            break;
        }
        case 0: printf("  Tam biet!\n"); break;
        default: printf("  Sai lua chon!\n");
        }
    } while (chon != 0); /* lap lai cho den khi chon 0 */
    return 0;
}

/* Duyet mang tim mat hang co ma trung voi "ma"; khong thay thi tra NULL */
MatHang *timMatHang(MatHang ds[], int n, const char *ma) {
    for (int i = 0; i < n; i++) if (!strcmp(ds[i].maHang, ma)) return &ds[i];
    return NULL;
}

/* Doi so tien (vd 1234567) thanh chuoi co dau cham ngan cach hang nghin (vd "1.234.567") */
void formatTien(long so, char *out) {
    char raw[32]; sprintf(raw, "%ld", so); /* doi so -> chuoi so tho */
    int len = (int)strlen(raw), start = raw[0] == '-', pos = start;
    if (start) out[0] = '-'; /* giu dau am neu co */
    for (int i = start; i < len; i++) {
        out[pos++] = raw[i];
        /* cu moi 3 chu so tinh tu phai thi chen 1 dau cham, tru vi tri cuoi cung */
        if ((len - 1 - i) % 3 == 0 && i != len - 1) out[pos++] = '.';
    }
    out[pos] = '\0';
}

/* Nhap thong tin 1 mat hang moi roi them vao cuoi danh sach ds */
void themMatHang(MatHang ds[], int *n) {
    if (*n >= MAX) { printf("  Danh sach day!\n"); return; }
    MatHang m;
    printf(" Ma hang: "); scanf("%9s", m.maHang);
    if (timMatHang(ds, *n, m.maHang)) { printf("  Ma da ton tai!\n"); return; } /* khong cho trung ma */
    printf(" Ten hang: "); scanf(" %39[^\n]", m.tenHang);
    printf(" Don vi: "); scanf("%9s", m.donVi);
    printf(" Gia nhap: "); scanf("%ld", &m.giaNhap);
    do { printf(" Gia ban(>nhap): "); scanf("%ld", &m.giaBan); } while (m.giaBan <= m.giaNhap); /* ep gia ban phai co lai */
    do { printf(" SL ton(>=0): "); scanf("%d", &m.soLuongTon); } while (m.soLuongTon < 0);
    m.daBan = 0; /* hang moi them thi chua ban duoc gi */
    ds[(*n)++] = m;
    printf("  [OK] Da them mat hang.\n");
}

/* Nhap kho: tim mat hang theo ma roi cong don them so luong vao ton kho */
void nhapThemHang(MatHang ds[], int n) {
    char ma[10]; int sl;
    printf(" Ma hang: "); scanf("%9s", ma);
    MatHang *m = timMatHang(ds, n, ma);
    if (!m) { printf("  Khong tim thay!\n"); return; }
    printf(" SL nhap them: "); scanf("%d", &sl);
    if (sl > 0) { m->soLuongTon += sl; printf("  [OK] Ton kho: %d\n", m->soLuongTon); }
}

/* Ban hang: kiem tra du hang khong, neu du thi tru ton kho + cong don so da ban */
int banHang(MatHang *mh, int soLuong) {
    if (soLuong <= 0 || soLuong > mh->soLuongTon) return 0; /* khong hop le hoac khong du hang */
    mh->soLuongTon -= soLuong;
    mh->daBan += soLuong;
    return 1;
}

/* In toan bo danh sach mat hang thanh bang co khung, gia tien da format dep */
void hienThiDS(MatHang ds[], int n) {
    if (n == 0) { printf("  Danh sach rong!\n"); return; }
    printf("\n+--------+--------------------+------+------------+------------+------+------+\n");
    printf("| %-6s | %-18s | %-4s | %10s | %10s | %-4s | %-4s |\n",
           "Ma", "Ten hang", "DVT", "GiaNhap", "GiaBan", "Ton", "DaBan");
    printf("+--------+--------------------+------+------------+------------+------+------+\n");
    for (int i = 0; i < n; i++) {
        char tNhap[32], tBan[32];
        formatTien(ds[i].giaNhap, tNhap); formatTien(ds[i].giaBan, tBan);
        printf("| %-6s | %-18s | %-4s | %10s | %10s | %-4d | %-4d |\n",
               ds[i].maHang, ds[i].tenHang, ds[i].donVi, tNhap, tBan, ds[i].soLuongTon, ds[i].daBan);
    }
    printf("+--------+--------------------+------+------------+------------+------+------+\n");
}

/* Liet ke cac mat hang co so luong ton kho duoi 5 (hang sap het) */
void lietKeSapHet(MatHang ds[], int n) {
    printf("  Sap het (ton<5):");
    int found = 0;
    for (int i = 0; i < n; i++)
        if (ds[i].soLuongTon < 5) { printf(" %s(%d)", ds[i].tenHang, ds[i].soLuongTon); found = 1; }
    printf(found ? "\n" : " khong co\n");
}

/* Cong don gia tri ton kho (theo gia nhap) va tong loi nhuan da thu (gia ban - gia nhap) */
void tongKhoLoiNhuan(MatHang ds[], int n) {
    long tonKho = 0, loiNhuan = 0;
    for (int i = 0; i < n; i++) {
        tonKho += (long)ds[i].soLuongTon * ds[i].giaNhap;              /* ton kho x gia nhap */
        loiNhuan += (long)ds[i].daBan * (ds[i].giaBan - ds[i].giaNhap); /* da ban x (lai moi don vi) */
    }
    char t1[32], t2[32];
    formatTien(tonKho, t1); formatTien(loiNhuan, t2);
    printf("  Gia tri ton kho : %sd\n", t1);
    printf("  Loi nhuan da thu: %sd\n", t2);
}

/* Hoan doi 2 mat hang qua con tro - phai truyen con tro (dia chi) thi
   thay doi moi "thuc su" tac dong len mang goc ben ngoai ham */
void swap(MatHang *a, MatHang *b) {
    MatHang t = *a;
    *a = *b;
    *b = t;
}

/* Sap xep noi bot (bubble sort) tang dan theo ten A-Z */
void sapXepTen(MatHang ds[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (strcmp(ds[j].tenHang, ds[j + 1].tenHang) > 0) swap(&ds[j], &ds[j + 1]);
}

/* Sap xep noi bot (bubble sort) giam dan theo so luong da ban */
void sapXepBan(MatHang ds[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (ds[j].daBan < ds[j + 1].daBan) swap(&ds[j], &ds[j + 1]);
}
