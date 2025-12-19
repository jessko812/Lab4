#pragma once
#include <algorithm>
#include <string>
#include <vector>
#include <stdexcept>

/**
 * @brief Исключение, возникающее при ошибках шифрования/дешифрования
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
 * @brief Класс для шифрования методом маршрутной перестановки
 * @class routeCipher
 * 
 * Реализует шифрование методом маршрутной перестановки (Route Cipher).
 * Текст записывается в таблицу по строкам, а считывается по столбцам
 * в обратном порядке согласно ключу.
 */
class routeCipher
{
private:
    int key; ///< Ключ шифрования (количество столбцов в таблице)
    
    /**
     * @brief Проверяет корректность ключа
     * @param k Ключ для проверки
     * @return Строковое представление ключа
     * @throw cipher_error Если ключ некорректен
     */
    std::string getValidKey(int k);
    
    /**
     * @brief Проверяет корректность открытого текста
     * @param s Открытый текст для проверки
     * @return Валидный открытый текст
     * @throw cipher_error Если текст некорректен
     */
    std::string getValidOpenText(const std::string& s);
    
    /**
     * @brief Проверяет корректность шифротекста
     * @param s Шифротекст для проверки
     * @return Валидный шифротекст
     * @throw cipher_error Если текст некорректен
     */
    std::string getValidCipherText(const std::string& s);

public:
    /**
     * @brief Удаленный конструктор по умолчанию
     */
    routeCipher() = delete;
    
    /**
     * @brief Конструктор класса routeCipher
     * @param k Ключ шифрования (положительное целое число)
     * @throw cipher_error Если ключ некорректен
     */
    routeCipher(int k);

    /**
     * @brief Шифрует открытый текст
     * @param open_text Открытый текст для шифрования
     * @return Зашифрованный текст
     * @throw cipher_error Если текст некорректен
     */
    std::string encrypt(const std::string& open_text);
    
    /**
     * @brief Дешифрует шифротекст
     * @param cipher_text Шифротекст для дешифрования
     * @return Расшифрованный текст
     * @throw cipher_error Если текст некорректен
     */
    std::string decrypt(const std::string& cipher_text);
};
