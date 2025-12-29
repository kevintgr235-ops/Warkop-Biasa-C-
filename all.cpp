#include <iostream>
using namespace std;

int main() {
    
    char namaMenu[5][20] = {"Kopi Hitam", "Kopi Susu", "Es Teh", "Teh Hangat", "Roti Bakar"};
    int hargaMenu[5] = {8000, 12000, 5000, 4000, 10000};
    int stokMenu[5] = {10, 8, 15, 12, 6};
    int saldo = 100000;
    char alamat[100];
    int pilihan, jumlah, total;
    char metodeBayar;
    bool loginBerhasil = false;
    bool lakukanPemesanan = true;
    cout << "==================================" << endl;
    cout << "   SISTEM PEMESANAN WARKOP" << endl;
    cout << "==================================" << endl;
    cout << "\n1. Login\n2. Daftar" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    if (pilihan == 1 || pilihan == 2) {
        loginBerhasil = true;
        cout << "\nLogin/daftar berhasil!" << endl;
        cout << "Saldo Anda: Rp " << saldo << endl;
    } else {
        cout << "Pilihan tidak valid!" << endl;
        return 0;
    }
    while (loginBerhasil && lakukanPemesanan) {
        cout << "\n==================================" << endl;
        cout << "          MENU WARKOP" << endl;
        cout << "==================================" << endl;
        for (int i = 0; i < 5; i++) {
            cout << (i+1) << ". " << namaMenu[i] 
                 << " - Rp " << hargaMenu[i] 
                 << " (Stok: " << stokMenu[i] << ")" << endl;
        }
        cout << "0. Keluar" << endl;
        cout << "\nPilih menu (1-5): ";
        cin >> pilihan;
        if (pilihan == 0) {
            cout << "\nTerima kasih!" << endl;
            break;
        } 
        if (pilihan < 1 || pilihan > 5) {
            cout << "\nPilihan tidak valid!" << endl;
            continue;
        } 
        int idx = pilihan - 1;
        cout << "Jumlah pesanan: ";
        cin >> jumlah;
        if (stokMenu[idx] < jumlah) {
            
            cout << "\n[PESANAN DIBATALKAN]" << endl;
            cout << "Stok tidak cukup! Stok tersedia: " << stokMenu[idx] << endl;
            cout << "Silakan pilih menu lain atau kurangi jumlah pesanan." << endl;
            continue; 
        }
        total = hargaMenu[idx] * jumlah;
        cout << "\n--- DETAIL PESANAN ---" << endl;
        cout << "Menu    : " << namaMenu[idx] << endl;
        cout << "Jumlah  : " << jumlah << endl;
        cout << "Total   : Rp " << total << endl;
        cout << "\nMasukkan alamat pengiriman: ";
        cin.ignore();
        cin.getline(alamat, 100);
        cout << "\nMetode Pembayaran:" << endl;
        cout << "1. Saldo (Rp " << saldo << ")" << endl;
        cout << "2. Tunai" << endl;
        cout << "Pilihan: ";
        cin >> metodeBayar;
        bool bayarBerhasil = false;
        int saldoSebelum = saldo; 
        if (metodeBayar == '1') {
            
            if (saldo >= total) {
                saldo -= total; 
                bayarBerhasil = true;
            } else {
                cout << "\nSaldo tidak cukup!" << endl;
                bayarBerhasil = false;
            }
        } else if (metodeBayar == '2') {
            int uangTunai;
            cout << "Masukkan jumlah uang: Rp ";
            cin >> uangTunai;
            
            if (uangTunai >= total) {
                bayarBerhasil = true;
                cout << "Kembalian: Rp " << (uangTunai - total) << endl;
            } else {
                cout << "\nUang tidak cukup!" << endl;
                bayarBerhasil = false;
            }
        } else {
            cout << "\nMetode pembayaran tidak valid!" << endl;
            bayarBerhasil = false;
        }
        if (bayarBerhasil) {    
            cout << "\n==================================" << endl;
            cout << "    *** BUKTI PEMBAYARAN ***" << endl;
            cout << "==================================" << endl;
            cout << "Menu    : " << namaMenu[idx] << endl;
            cout << "Jumlah  : " << jumlah << endl;
            cout << "Total   : Rp " << total << endl;
            cout << "Alamat  : " << alamat << endl;
            cout << "==================================" << endl;
            cout << "\nStatus  : DIBAYAR" << endl;
            cout << "Saldo Anda sekarang: Rp " << saldo << endl;         
            cout << "\n[NOTIFIKASI KE DAPUR]" << endl;
            cout << "Pesanan baru masuk!" << endl;            
            stokMenu[idx] -= jumlah;
            cout << "Stok " << namaMenu[idx] << " tersisa: " << stokMenu[idx] << endl;            
            cout << "\nStatus: DIPROSES" << endl;
            cout << "... Pesanan sedang diproses ..." << endl;            
            cout << "\n[NOTIFIKASI] Pesanan Anda SIAP!" << endl;           
            cout << "\n*** PESANAN SELESAI ***" << endl;
            cout << "Silakan ambil pesanan Anda." << endl;            
        } else {           
            cout << "\n[PESANAN DIBATALKAN OTOMATIS]" << endl;
            cout << "Pembayaran gagal!" << endl;       
            if (metodeBayar == '1' && saldo != saldoSebelum) {
                saldo = saldoSebelum; // Refund/kembalikan saldo
                cout << "Saldo dikembalikan: Rp " << saldo << endl;
            }         
            cout << "Pesanan dibatalkan. Silakan coba lagi." << endl;
        } 
        char pesanLagi;
        cout << "\n\nPesan lagi? (y/n): ";
        cin >> pesanLagi;
        
        if (pesanLagi == 'n' || pesanLagi == 'N') {
            lakukanPemesanan = false;
        }
    }
    cout << "\n==================================" << endl;
    cout << "  Terima kasih telah berbelanja!" << endl;
    cout << "==================================" << endl;
    return 0;
}
