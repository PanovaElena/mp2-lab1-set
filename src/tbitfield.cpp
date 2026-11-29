// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#include "tbitfield.h"

namespace
{
    const int BitsPerWord = sizeof(TELEM) * 8;
}

TBitField::TBitField(int len) : BitLen(len)
{
    if (len < 0)
        throw "Отрицательная длина битового поля";
    MemLen = len / BitsPerWord;
    if (len % BitsPerWord != 0)
        ++MemLen;
    pMem = new TELEM[MemLen]{};
}

TBitField::TBitField(const TBitField &bf) : TBitField(bf.BitLen)
{
    for (int i = 0; i < MemLen; ++i)
        pMem[i] = bf.pMem[i];
}

TBitField::~TBitField()
{
    delete[] pMem;
}

int TBitField::GetMemIndex(const int n) const
{
    if (n < 0 || n >= BitLen)
        throw "Номер бита вне диапазона";
    return n / BitsPerWord;
}

TELEM TBitField::GetMemMask(const int n) const
{
    return TELEM(1) << (n % BitsPerWord);
}

int TBitField::GetLength() const
{
    return BitLen;
}

void TBitField::SetBit(const int n)
{
    int index = GetMemIndex(n);
    pMem[index] |= GetMemMask(n);
}

void TBitField::ClrBit(const int n)
{
    int index = GetMemIndex(n);
    pMem[index] &= ~GetMemMask(n);
}

int TBitField::GetBit(const int n) const
{
    int index = GetMemIndex(n);
    return (pMem[index] & GetMemMask(n)) != 0;
}

TBitField& TBitField::operator=(const TBitField &bf)
{
    if (this == &bf)
        return *this;

    TELEM *newMem = new TELEM[bf.MemLen];
    for (int i = 0; i < bf.MemLen; ++i)
        newMem[i] = bf.pMem[i];

    delete[] pMem;
    pMem = newMem;
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;
    return *this;
}

int TBitField::operator==(const TBitField &bf) const
{
    if (BitLen != bf.BitLen)
        return 0;
    for (int i = 0; i < MemLen; ++i)
        if (pMem[i] != bf.pMem[i])
            return 0;
    return 1;
}

int TBitField::operator!=(const TBitField &bf) const
{
    return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf)
{
    TBitField result(BitLen > bf.BitLen ? BitLen : bf.BitLen);
    for (int i = 0; i < MemLen; ++i)
        result.pMem[i] = pMem[i];
    for (int i = 0; i < bf.MemLen; ++i)
        result.pMem[i] |= bf.pMem[i];
    return result;
}

TBitField TBitField::operator&(const TBitField &bf)
{
    TBitField result(BitLen > bf.BitLen ? BitLen : bf.BitLen);
    for (int i = 0; i < MemLen && i < bf.MemLen; ++i)
        result.pMem[i] = pMem[i] & bf.pMem[i];
    return result;
}

TBitField TBitField::operator~()
{
    TBitField result(BitLen);
    for (int i = 0; i < BitLen; ++i)
        if (!GetBit(i))
            result.SetBit(i);
    return result;
}

std::istream &operator>>(std::istream &istr, TBitField &bf)
{
    for (int i = 0; i < bf.BitLen; ++i)
    {
        char bit;
        if (!(istr >> bit))
            break;
        if (bit == '1')
            bf.SetBit(i);
        else if (bit == '0')
            bf.ClrBit(i);
        else
        {
            istr.setstate(std::ios::failbit);
            break;
        }
    }
    return istr;
}

std::ostream &operator<<(std::ostream &ostr, const TBitField &bf)
{
    for (int i = 0; i < bf.BitLen; ++i)
        ostr << bf.GetBit(i);
    return ostr;
}
