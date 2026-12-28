
#include "Bengkel.h"

int main() {

    List_Mechanic L;
    createList(L);

    // data awal: 3 parent, 5 child
    insert_last_mechanic(L, allocate_mechanic({"John", 160}));
    insert_last_mechanic(L, allocate_mechanic({"Errick", 600}));
    insert_last_mechanic(L, allocate_mechanic({"Paul", 1400}));
    add_bike(L, "John", {"Yamaha_Vega_R", 110, "Front_brake_fluid"});
    add_bike(L, "John", {"Honda_Vario_160", 156.9, "Oil_change"});
    add_bike(L, "Errick", {"Yamaha_NMAX", 200, "Disc_brake_mod"});
    add_bike(L, "Errick", {"Yamaha_R25", 249.5, "Steering_bearing"});
    add_bike(L, "Paul", {"Ducati_1199_P", 1198, "Cooling_problems"});

    int pilih, menu;
    string name;
    Infotype_Mechanic m;
    Infotype_Bike b;
    Adr_Mechanic p;

    do {

        cout << "\n========== SISTEM BENGKEL MOTOR ==========\n"
             << "1. Menu Mekanik\n"
             << "2. Menu Servis\n"
             << "3. Tampilkan Semua\n"
             << "0. Keluar\n"
             << "Pilih: ";
        cin >> pilih;

        switch (pilih) {

            case 1:
                do {
                    cout << "\n========== MENU MEKANIK ==========\n"
                         << "1. Tambah mekanik\n"
                         << "2. Hapus mekanik\n"
                         << "3. Cari mekanik\n"
                         << "4. Tampilkan mekanik\n"
                         << "0. Kembali\n"
                         << "Pilih: ";
                    cin >> menu;

                    switch (menu) {

                        case 1:
                            cout << "Nama mekanik: ";
                            cin >> name;
                            cout << "Kemampuan CC: ";
                            cin >> m.handleCC;

                            m.name = name;

                            if (search_mechanic(L, name) != NULL) {
                                cout << "Mekanik sudah ada\n";
                            } else {
                                insert_last_mechanic(L, allocate_mechanic(m));
                                cout << "Mekanik berhasil ditambahkan\n";
                            }
                            break;

                        case 2:
                            cout << "Nama mekanik: ";
                            cin >> name;
                            del_mechanic(L, name);
                            break;

                        case 3:
                            cout << "Nama mekanik: ";
                            cin >> name;

                            if (search_mechanic(L, name) != NULL) {
                                cout << "Mekanik ditemukan\n";
                                print_bike(search_mechanic(L, name));
                            } else {
                                cout << "Mekanik tidak ditemukan\n";
                            }
                            break;

                        case 4:
                            print_all(L);
                            break;

                    }

                } while (menu != 0);
                break;

            case 2:
                do {
                    cout << "\n========== MENU SERVIS ==========\n"
                         << "1. Tambah motor (Enqueue)\n"
                         << "2. Selesaikan motor (Dequeue)\n"
                         << "3. Cari motor\n"
                         << "4. Tampilkan motor\n"
                         << "0. Kembali\n"
                         << "Pilih: ";
                    cin >> menu;

                    switch (menu) {

                        case 1:
                            cout << "Nama mekanik: ";
                            cin >> name;

                            cout << "Nama motor: ";
                            cin >> b.name;
                            cout << "CC motor: ";
                            cin >> b.cc;
                            cout << "Masalah (pakai_underscore): ";
                            cin >> b.problems;

                            if (add_bike(L, name, b)) {
                                cout << "Motor masuk antrean\n";
                            }
                            break;

                        case 2:
                            cout << "Nama mekanik: ";
                            cin >> name;
                            del_bike(L, name);
                            break;

                        case 3:
                            cout << "Nama mekanik: ";
                            cin >> name;
                            cout << "Nama motor: ";
                            cin >> b.name;

                            if (search_bike(L, name, b.name) != NULL) {
                                cout << "Motor ditemukan\n";
                            } else {
                                cout << "Motor tidak ditemukan\n";
                            }
                            break;

                        case 4:
                            cout << "\n========== DAFTAR MOTOR ==========\n";

                            p = L.first;

                            while (p != NULL) {
                                cout << "\nMekanik: " << p->info.name << endl;
                                print_bike(p);
                                p = p->next;
                            }
                            break;

                    }

                } while (menu != 0);
                break;

            case 3:
                cout << "\n========== SELURUH DATA BENGKEL ==========\n";
                print_all(L);
                break;

        }

    } while (pilih != 0);

    while (L.first != NULL) {
        del_mechanic(L, L.first->info.name);
    }

    return 0;
}
