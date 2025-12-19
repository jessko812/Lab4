#include "modAlphaCipher.h"
#include <locale>
#include <algorithm>
#include <iostream>

/**
 * @brief Конструктор класса modAlphaCipher
 * @param skey Ключ шифрования
 * @throw cipher_error Если ключ некорректен
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey)
{
    for (unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    key = convert(getValidKey(skey));
}

/**
 * @brief Шифрует открытый текст
 * @param open_text Открытый текст для шифрования
 * @return Зашифрованный текст
 * @details
 * 1. Текст преобразуется в вектор индексов
 * 2. Каждый индекс складывается с соответствующим ключом по модулю 33
 * 3. Результат преобразуется обратно в строку
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text)
{
    std::vector<int> work;
    std::wstring upperText = getValidOpenText(open_text);
    for (auto c : upperText) {
        work.push_back(alphaNum[c]);
    }
    for(unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % numAlpha.size();
    }
    return convert(work);
}

/**
 * @brief Дешифрует шифротекст
 * @param cipher_text Шифротекст для дешифрования
 * @return Расшифрованный текст
 * @details
 * 1. Шифротекст преобразуется в вектор индексов
 * 2. Из каждого индекса вычитается ключ (добавляется размер алфавита)
 * 3. Результат берется по модулю 33
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text)
{
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for(unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + numAlpha.size() - key[i % key.size()]) % numAlpha.size();
    }
    return convert(work);
}

/**
 * @brief Преобразует строку в вектор индексов
 * @param s Входная строка
 * @return Вектор индексов символов
 */
std::vector<int> modAlphaCipher::convert(const std::wstring& s)
{
    std::vector<int> result;
    for(auto c : s) {
        result.push_back(alphaNum[c]);
    }
    return result;
}

/**
 * @brief Преобразует вектор индексов в строку
 * @param v Вектор индексов
 * @return Строка символов
 */
std::wstring modAlphaCipher::convert(const std::vector<int>& v)
{
    std::wstring result;
    for(auto i : v) {
        result.push_back(numAlpha[i]);
    }
    return result;
}

/**
 * @brief Приводит строку к верхнему регистру
 * @param s Входная строка
 * @return Строка в верхнем регистре
 */
std::wstring modAlphaCipher::toUpperCase(const std::wstring& s)
{
    std::wstring result = s;
    for (auto& c : result) {
        c = std::towupper(c);
    }
    return result;
}

/**
 * @brief Удаляет не-алфавитные символы из строки
 * @param s Входная строка
 * @return Очищенная строка
 */
std::wstring modAlphaCipher::removeNonAlpha(const std::wstring& s)
{
    std::wstring result;
    for (auto c : s) {
        if (std::iswalpha(c)) {
            result.push_back(c);
        }
    }
    return result;
}

/**
 * @brief Публичный метод для удаления не-алфавитных символов
 * @param s Входная строка
 * @return Очищенная строка в верхнем регистре
 */
std::wstring modAlphaCipher::removeNonAlphaPublic(const std::wstring& s)
{
    return toUpperCase(removeNonAlpha(s));
}

/**
 * @brief Проверяет корректность ключа
 * @param s Ключ для проверки
 * @return Валидный ключ
 * @throw cipher_error Если ключ пуст, содержит не-алфавитные символы или слабый
 */
std::wstring modAlphaCipher::getValidKey(const std::wstring& s)
{
    if (s.empty()) {
        throw cipher_error("Empty key");
    }
    
    std::wstring tmp(s);
    for (auto& c : tmp) {
        if (!std::iswalpha(c)) {
            throw cipher_error("Invalid key: contains non-alphabetic characters");
        }
        if (std::iswlower(c)) {
            c = std::towupper(c);
        }
    }
    
    bool allSame = true;
    for (size_t i = 1; i < tmp.size(); i++) {
        if (tmp[i] != tmp[0]) {
            allSame = false;
            break;
        }
    }
    if (allSame) {
        throw cipher_error("Weak key: all characters are the same");
    }
    
    return tmp;
}

/**
 * @brief Проверяет корректность открытого текста
 * @param s Открытый текст для проверки
 * @return Валидный открытый текст
 * @throw cipher_error Если текст пуст после очистки
 */
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp = removeNonAlpha(s);
    
    if (tmp.empty()) {
        throw cipher_error("Empty open text");
    }
    
    return toUpperCase(tmp);
}

/**
 * @brief Проверяет корректность шифротекста
 * @param s Шифротекст для проверки
 * @return Валидный шифротекст
 * @throw cipher_error Если текст пуст или содержит недопустимые символы
 */
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty()) {
        throw cipher_error("Empty cipher text");
    }
    
    for (auto c : s) {
        if (!std::iswalpha(c) || !std::iswupper(c)) {
            throw cipher_error("Invalid cipher text: must contain only uppercase letters");
        }
    }
    
    return s;
}
