#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <vector>
#include <iomanip>
#include <sstream>
using namespace std;

// Fungsi format angka dengan titik pemisah ribuan
string format_number(long long num) {
    string result = to_string(num);
    int pos = result.length() - 3;
    while (pos > 0) {
        result.insert(pos, ".");
        pos -= 3;
    }
    return result;
}

// Fungsi format double dengan titik pemisah ribuan
string format_double(double num) {
    stringstream ss;
    ss << fixed << setprecision(0) << num;
    string result = ss.str();
    int pos = result.length() - 3;
    while (pos > 0) {
        result.insert(pos, ".");
        pos -= 3;
    }
    return result;
}

int main() {

    string nama_pembeli, nama_makanan;
    long long harga = 0, jumlah = 0, total = 0;
    char lagi = 'y';

    do {
        cout << "=== KANTIN MPRUY ===" << endl;

        cout << "Nama pembeli\t: ";
        getline(cin >> ws, nama_pembeli);

        // Reset total dan list item untuk pembeli baru
        total = 0;
        vector<string> item_names;
        vector<long long> item_prices;
        vector<long long> item_quantities;
        char lagi_item = 'y';

        do {
            cout << "Nama makanan\t: ";
            getline(cin >> ws, nama_makanan);

            string harga_input, jumlah_input;
            cout << "Harga satuan\t (Rp): ";
            cin >> harga_input;
            cout << "Jumlah beli\t: ";
            cin >> jumlah_input;

            auto parse_ll = [](const string &s, long long &out) {
                string cleaned;
                for (char c : s) {
                    if (c == '.' || c == ',') continue; // buang pemisah ribuan
                    if (!isdigit(static_cast<unsigned char>(c))) return false;
                    cleaned += c;
                }
                if (cleaned.empty()) return false;
                try {
                    out = stoll(cleaned);
                } catch (...) {
                    return false;
                }
                return true;
            };

            if (!parse_ll(harga_input, harga) || !parse_ll(jumlah_input, jumlah) || harga <= 0 || jumlah <= 0) {
                cout << "Input harga/jumlah tidak valid. Ulangi item.\n\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            // Simpan item ke list
            item_names.push_back(nama_makanan);
            item_prices.push_back(harga);
            item_quantities.push_back(jumlah);

            // Tambah ke total harga belanja
            total += harga * jumlah;

            cout << "Tambah item lagi? (y/n): ";
            cin >> lagi_item;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (lagi_item == 'y' || lagi_item == 'Y');

        // Logika diskon
        double total_belanja = static_cast<double>(total);
        char punya_ktm;
        double diskon_persen = 0.0;
        double diskon_ktm = 0.0;

        // Validasi: belanja tidak boleh negatif atau 0
        if (total_belanja <= 0) {
            cout << "Total belanja harus lebih dari 0!" << endl;
            cout << "Input diulang.\n\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cout << "Punya KTM UPN? (y/n): ";
        cin >> punya_ktm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Hitung diskon kelipatan (10% per 75.000)
        if (total_belanja >= 75000) {
            int kelipatan = static_cast<int>(total_belanja / 75000);
            diskon_persen = kelipatan * 0.1;
        }

        // Diskon KTM 5% tambahan
        if (punya_ktm == 'y' || punya_ktm == 'Y') {
            diskon_ktm = 0.05;
        }

        // Total diskon (maksimum 30%)
        double total_diskon_persen = diskon_persen + diskon_ktm;
        if (total_diskon_persen > 0.3) {
            total_diskon_persen = 0.3;
        }

        double jumlah_diskon = total_belanja * total_diskon_persen;
        double total_bayar = total_belanja - jumlah_diskon;

        // Hitung pajak 10%
        double pajak = total_bayar * 0.1;
        double total_akhir = total_bayar + pajak;

        // Validasi: total bayar tidak boleh 0 atau negatif
        if (total_bayar <= 0) {
            cout << "Error: Total bayar tidak boleh gratis atau negatif!" << endl;
            cout << "Input diulang.\n\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Input uang yang diberikan pembeli
        string uang_input;
        long long uang_diberikan = 0;
        bool uang_valid = false;

        while (!uang_valid) {
            cout << "\nUang yang diberikan (Rp): ";
            cin >> uang_input;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            auto parse_ll = [](const string &s, long long &out) {
                string cleaned;
                for (char c : s) {
                    if (c == '.' || c == ',') continue;
                    if (!isdigit(static_cast<unsigned char>(c))) return false;
                    cleaned += c;
                }
                if (cleaned.empty()) return false;
                try {
                    out = stoll(cleaned);
                } catch (...) {
                    return false;
                }
                return true;
            };

            if (!parse_ll(uang_input, uang_diberikan) || uang_diberikan <= 0) {
                cout << "Input uang tidak valid. Harus angka positif." << endl;
                continue;
            }

            if (uang_diberikan < static_cast<long long>(total_akhir)) {
                cout << "Uang tidak cukup! Kurang Rp " << format_number(static_cast<long long>(total_akhir) - uang_diberikan) << endl;
                continue;
            }

            uang_valid = true;
        }

        long long kembalian = uang_diberikan - static_cast<long long>(total_akhir);

        // Rincian
        cout << "\n=== RINCIAN ===" << endl;
        cout << "Total belanja: Rp " << format_double(total_belanja) << endl;
        cout << "Diskon kelipatan: " << (diskon_persen * 100) << "%" << endl;
        cout << "Diskon KTM: " << (diskon_ktm * 100) << "%" << endl;
        cout << "Total diskon: " << (total_diskon_persen * 100) << "% (Rp " << format_double(jumlah_diskon) << ")" << endl;
        cout << "Total setelah diskon: Rp " << format_double(total_bayar) << endl;
        cout << "Pajak 10%: Rp " << format_double(pajak) << endl;
        cout << "Total akhir: Rp " << format_double(total_akhir) << endl;

        // Struk jajan
        cout << "\n=== STRUK JAJAN EUY ===" << endl;
        cout << "Nama Pembeli\t: " << nama_pembeli << endl;
        cout << "------------------------" << endl;
        cout << "DAFTAR ITEM:" << endl;
        for (size_t i = 0; i < item_names.size(); i++) {
            long long subtotal = item_prices[i] * item_quantities[i];
            cout << item_names[i] << " x" << item_quantities[i] 
                 << " @ Rp" << format_number(item_prices[i]) << " = Rp" << format_number(subtotal) << endl;
        }
        cout << "------------------------" << endl;
        cout << "Total Awal\t: Rp " << format_number(total) << endl;
        cout << "Potongan Diskon\t: Rp " << format_double(jumlah_diskon) << endl;
        cout << "Subtotal\t: Rp " << format_double(total_bayar) << endl;
        cout << "Pajak 10%\t: Rp " << format_double(pajak) << endl;
        cout << "Total Bayar\t: Rp " << format_double(total_akhir) << endl;
        cout << "------------------------" << endl;
        cout << "Uang Diberikan\t: Rp " << format_number(uang_diberikan) << endl;
        cout << "Kembalian\t: Rp " << format_number(kembalian) << endl;
        cout << "------------------------" << endl;

        cout << "\nAda pembeli lain? (y/n): ";
        cin >> lagi;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (lagi == 'y' || lagi == 'Y');

    cout << "Terima kasih sudah berbelanja di Kantin Mpruy! Sampai jumpa lagi!" << endl;
    return 0;
}