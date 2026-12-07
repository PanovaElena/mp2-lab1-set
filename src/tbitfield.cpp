// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#include "tbitfield.h"

TBitField::TBitField(int len)
{
    if (len < 0) throw std::invalid_argument("Len must be >= 0");
    
    BitLen = len;
    const int temp = sizeof(TELEM) * 8;
    MemLen = (BitLen + temp - 1) / temp;
    pMem = new TELEM[MemLen];
    for (size_t i = 0; i < MemLen; ++i) pMem[i] = 0;
}

TBitField::TBitField(const TBitField &bf):BitLen(bf.BitLen), MemLen(bf.MemLen) // конструктор копирования
{
    pMem = new TELEM[MemLen];
    for (size_t i = 0; i < MemLen; ++i) pMem[i] = bf.pMem[i];
}

TBitField::~TBitField()
{
    delete[] pMem;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
    return n / (sizeof(TELEM) * 8);
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{
    return TELEM(1) << (n & (sizeof(TELEM) * 8 - 1));
}

// доступ к битам битового поля

int TBitField::GetLength(void) const // получить длину (к-во битов)
{
    return BitLen;
}

void TBitField::SetBit(const int n) // установить бит
{
    if (n < 0 || n >= BitLen) throw std::out_of_range("no bit");

    pMem[GetMemIndex(n)] |= GetMemMask(n);
}

void TBitField::ClrBit(const int n) // очистить бит
{
    if (n < 0 || n >= BitLen) throw std::out_of_range("no bit");

    pMem[GetMemIndex(n)] &= ~GetMemMask(n);
}

int TBitField::GetBit(const int n) const // получить значение бита
{
    if (n < 0 || n >= BitLen) throw std::out_of_range("no bit");

    return (pMem[GetMemIndex(n)] & GetMemMask(n)) != 0;
}

// битовые операции

TBitField& TBitField::operator=(const TBitField &bf) // присваивание
{
    if (this == &bf) return *this;

    if (MemLen != bf.MemLen) {
        delete[] pMem;
        MemLen = bf.MemLen;
        pMem = new TELEM[MemLen];
    }

    BitLen = bf.BitLen;
    for (size_t i = 0; i < MemLen; ++i) pMem[i] = bf.pMem[i];

    return *this;
}

int TBitField::operator==(const TBitField &bf) const // сравнение
{
    if (BitLen != bf.BitLen) return 0;

    for (size_t i = 0; i < MemLen; ++i)
        if (pMem[i] != bf.pMem[i]) return 0;
    return 1;
}

int TBitField::operator!=(const TBitField &bf) const // сравнение
{
    return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf) // операция "или"
{
    int len = BitLen;
    if (bf.BitLen > len) len = bf.BitLen;
    TBitField temp(len);
    for (size_t i = 0; i < MemLen; ++i) temp.pMem[i] = pMem[i];

    for (size_t i = 0; i < bf.MemLen; ++i) temp.pMem[i] |= bf.pMem[i];

    return temp;
}

TBitField TBitField::operator&(const TBitField &bf) // операция "и"
{
    int len = BitLen;
    if (bf.BitLen > len) len = bf.BitLen;
    TBitField temp(len);
    for (size_t i = 0; i < MemLen; ++i) temp.pMem[i] = pMem[i];

    for (size_t i = 0; i < bf.MemLen; ++i) temp.pMem[i] &= bf.pMem[i];

    return temp;
}

TBitField TBitField::operator~(void) // отрицание
{
    TBitField temp(BitLen);
    for (size_t i = 0; i < MemLen; ++i) temp.pMem[i] = ~pMem[i];

    int bits = BitLen % (sizeof(TELEM) * 8);
    if (bits != 0 && MemLen > 0) {
        TELEM mask = (TELEM(1) << bits) - TELEM(1);
        temp.pMem[MemLen - 1] &= mask;
    }
    return temp;
}

// ввод/вывод

std::istream &operator>>(std::istream &istr, TBitField &bf) // ввод
{
    for (size_t i = 0; i < bf.BitLen; ++i) {
        char ch;
        istr >> ch;
        if (ch == '1') bf.SetBit(i);
        else if (ch == '0') bf.ClrBit(i);
        else break;
    }
    return istr;
}

std::ostream &operator<<(std::ostream &ostr, const TBitField &bf) // вывод
{
    for (int i = 0; i < bf.BitLen; ++i) ostr << bf.GetBit(i);
    return ostr;
}
