/*
 * Dosya: User.h
 * Hazirlayan: Ahunisa Dogdu (152120251138)
 * Tarih: 21.12.2026
 * Aciklama: Sistemdeki tum kullanicilar icin soyut temel sinif (abstract base class) tanimi.
 */

#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>
using namespace std;

class Department;

// Ogrenci ve ogretim elemanlarinin ortak ozellik ve arayuzlerini tutan soyut sinif
class User {
protected:
    int userID;       // Kullanicinin benzersiz kimlik numarasi
    string name;      // Kullanicinin ad soyad bilgisi
    string username;  // Sisteme giris kullanici adi
    string password;  // Sisteme giris sifresi

public:
    User(int id, string name, string username, string password);
    virtual ~User(); // Polimorfik bellek temizligi icin sanal yikici

    int getID() const;
    string getName() const;
    // Giris bilgilerinin dogrulugunu kontrol eder
    bool checkAccount(const string& user, const string& pass) const;

    // Alt siniflarin kendine gore doldurmasi gereken saf sanal metotlar
    virtual string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif
