// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#include "tbitfield.h"

#include <stdexcept>

namespace
{
const int BITS_PER_ELEM = static_cast<int>(sizeof(TELEM) * 8);
}

TBitField::TBitField(int len)
  : BitLen(len), pMem(0), MemLen(0)
{
  if (len < 0)
    throw std::invalid_argument("TBitField length must not be negative");

  MemLen = len / BITS_PER_ELEM + (len % BITS_PER_ELEM != 0 ? 1 : 0);
  pMem = new TELEM[MemLen]();
}

TBitField::TBitField(const TBitField &bf) // конструктор копирования
  : BitLen(bf.BitLen), pMem(0), MemLen(bf.MemLen)
{
  pMem = new TELEM[MemLen]();
  for (int i = 0; i < MemLen; ++i)
    pMem[i] = bf.pMem[i];
}

TBitField::~TBitField()
{
  delete[] pMem;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
  return n / BITS_PER_ELEM;
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{
  return static_cast<TELEM>(1) << (n % BITS_PER_ELEM);
}

// доступ к битам битового поля

int TBitField::GetLength(void) const // получить длину (к-во битов)
{
  return BitLen;
}

void TBitField::SetBit(const int n) // установить бит
{
  if (n < 0 || n >= BitLen)
    throw std::out_of_range("TBitField bit index is out of range");

  pMem[GetMemIndex(n)] |= GetMemMask(n);
}

void TBitField::ClrBit(const int n) // очистить бит
{
  if (n < 0 || n >= BitLen)
    throw std::out_of_range("TBitField bit index is out of range");

  pMem[GetMemIndex(n)] &= ~GetMemMask(n);
}

int TBitField::GetBit(const int n) const // получить значение бита
{
  if (n < 0 || n >= BitLen)
    throw std::out_of_range("TBitField bit index is out of range");

  return (pMem[GetMemIndex(n)] & GetMemMask(n)) != 0 ? 1 : 0;
}

// битовые операции

TBitField& TBitField::operator=(const TBitField &bf) // присваивание
{
  if (this != &bf)
  {
    // сначала я выделяю новую память, если не прокатывает то просто поле поп режнему можно использовать
    TELEM *newMem = new TELEM[bf.MemLen]();
    for (int i = 0; i < bf.MemLen; ++i)
      newMem[i] = bf.pMem[i];

    delete[] pMem;
    pMem = newMem;
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;
  }
  return *this;
}

int TBitField::operator==(const TBitField &bf) const // сравнение
{
  if (BitLen != bf.BitLen)
    return 0;

  for (int i = 0; i < MemLen; ++i)
    if (pMem[i] != bf.pMem[i])
      return 0;

  return 1;
}

int TBitField::operator!=(const TBitField &bf) const // сравнение
{
  return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf) // операция "или"
{
  const int len = BitLen > bf.BitLen ? BitLen : bf.BitLen;
  TBitField result(len);

  for (int i = 0; i < result.MemLen; ++i)
  {
    const TELEM left = i < MemLen ? pMem[i] : static_cast<TELEM>(0);
    const TELEM right = i < bf.MemLen ? bf.pMem[i] : static_cast<TELEM>(0);
    result.pMem[i] = left | right;
  }

  return result;
}

TBitField TBitField::operator&(const TBitField &bf) // операция "и"
{
  const int len = BitLen > bf.BitLen ? BitLen : bf.BitLen;
  TBitField result(len);

  for (int i = 0; i < result.MemLen; ++i)
  {
    const TELEM left = i < MemLen ? pMem[i] : static_cast<TELEM>(0);
    const TELEM right = i < bf.MemLen ? bf.pMem[i] : static_cast<TELEM>(0);
    result.pMem[i] = left & right;
  }

  return result;
}

TBitField TBitField::operator~(void) // отрицание
{
  TBitField result(BitLen);

  for (int i = 0; i < MemLen; ++i)
    result.pMem[i] = ~pMem[i];

  // в ласт слове инвертировались также биты за пределами поля
  const int tailBits = BitLen % BITS_PER_ELEM;
  if (tailBits != 0)
    result.pMem[MemLen - 1] &=
      (static_cast<TELEM>(1) << tailBits) - static_cast<TELEM>(1);

  return result;
}

// ввод/вывод

std::istream &operator>>(std::istream &istr, TBitField &bf) // ввод
{
  // простой формат- bf.GetLength() символов 0/1, первый символ соотв биту 0. пробелы перед символом и между пропускаются
  TBitField result(bf.GetLength());
  char ch;

  for (int i = 0; i < result.BitLen; ++i)
  {
    if (!(istr >> ch))
      return istr;

    if (ch != '0' && ch != '1')
    {
      istr.putback(ch);
      istr.setstate(std::ios::failbit);
      return istr;
    }

    if (ch == '1')
      result.SetBit(i);
  }

  bf = result;
  return istr;
}

std::ostream &operator<<(std::ostream &ostr, const TBitField &bf) // вывод
{
  for (int i = 0; i < bf.BitLen; ++i)
    ostr << (bf.GetBit(i) ? '1' : '0');

  return ostr;
}
