/*
 * Dosya: User.cpp
 * Hazirlayan: Ahunisa Dogdu (152120251138)
 * Tarih: 21.12.2026
 * Aciklama: User soyut temel sinifinin metot gerceklemeleri.
 */

#include "User.h"

// Kullanici temel bilgilerini atayan kurucu fonksiyon
User::User(int id, string name, string username, string password)
    : userID(id), name(name), username(username), password(password) {}

// Sanal yikici fonksiyon
User::~User() {}

// Kullanici ID degerini dondurur
int User::getID() const {
    return userID;
}

// Kullanici adini dondurur
string User::getName() const {
    return name;
}

// Girilen kullanici adi ve sifreyi kayitli bilgilerle karsilastirir
bool User::checkAccount(const string& user, const string& pass) const {
    return (username == user && password == pass);
}
