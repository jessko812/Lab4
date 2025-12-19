#pragma once
#include <vector>
#include <string>
#include <map>
#include <cctype>
#include <stdexcept>
#include <locale>

/**
 * @brief Исключение для ошибок шифрования
 * @class cipher_error
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор исключения
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg) : 
        std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс для шифрования модифицированным алфавитным шифром
 * @class modAlphaCipher
 * 
 * Реализует шифр на основе алфавита русского языка.
 * Использует шифрование методом сложения по модулю длины алфавита.
 */
class modAlphaCipher
{
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Русский алфавит
    std::map<wchar_t, int> alphaNum; ///< Отображение буква->индекс
    std::vector<int> key; ///< Ключ в числовом формате
    
    /**
     * @brief Преобразует строку в вектор индексов
     * @param s Входная строка
     * @return Вектор индексов символов
     */
    std::vector<int> convert(const std::wstring& s);
    
    /**
     * @brief Преобразует вектор индексов в строку
     * @param v Вектор индексов
     * @return Строка символов
     */
    std::wstring convert(const std::vector<int>& v);
    
    /**
     * @brief Приводит строку к верхнему регистру
     * @param s Входная строка
     * @return Строка в верхнем регистре
     */
    std::wstring toUpperCase(const std::wstring& s);
    
    /**
     * @brief Проверяет корректность ключа
     * @param s Ключ для проверки
     * @return Валидный ключ
     * @throw cipher_error Если ключ некорректен
     */
    std::wstring getValidKey(const std::wstring& s);
    
    /**
     * @brief Проверяет корректность открытого текста
     * @param s Открытый текст для проверки
     * @return Валидный открытый текст
     * @throw cipher_error Если текст некорректен
     */
    std::wstring getValidOpenText(const std::wstring& s);
    
    /**
     * @brief Проверяет корректность шифротекста
     * @param s Шифротекст для проверки
     * @return Валидный шифротекст
     * @throw cipher_error Если текст некорректен
     */
    std::wstring getValidCipherText(const std::wstring& s);
    
    /**
     * @brief Удаляет не-алфавитные символы из строки
     * @param s Входная строка
     * @return Очищенная строка
     */
    std::wstring removeNonAlpha(const std::wstring& s);

public:
    /**
     * @brief Удаленный конструктор по умолчанию
     */
    modAlphaCipher() = delete;
    
    /**
     * @brief Конструктор класса modAlphaCipher
     * @param skey Ключ шифрования (строка)
     * @throw cipher_error Если ключ некорректен
     */
    modAlphaCipher(const std::wstring& skey);
    
    /**
     * @brief Шифрует открытый текст
     * @param open_text Открытый текст для шифрования
     * @return Зашифрованный текст
     * @throw cipher_error Если текст некорректен
     */
    std::wstring encrypt(const std::wstring& open_text);
    
    /**
     * @brief Дешифрует шифротекст
     * @param cipher_text Шифротекст для дешифрования
     * @return Расшифрованный текст
     * @throw cipher_error Если текст некорректен
     */
    std::wstring decrypt(const std::wstring& cipher_text);
    
    /**
     * @brief Публичный метод для удаления не-алфавитных символов
     * @param s Входная строка
     * @return Очищенная строка в верхнем регистре
     */
    std::wstring removeNonAlphaPublic(const std::wstring& s);
};
