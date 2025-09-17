#include <iostream>
#include <algorithm>
#include <vector>
int main() {
    char matrix[2][13];

    // таблица https://www.industrialnets.ru/files/misc/ascii.pdf присвоение начального элемента
    char firstChar = 'A';

    //заполнение матрицы что бы был круг т.е. ABC итд KLM верхняя часть и  ZYX и тд NOP нижняя часть тоесть был круг
    // https://acmp.ru/asp/do/index.asp?main=topic&id_section=4&id_topic=38
    for (int i = 0; i < 13; i++){
        matrix[0][i] = firstChar++; // заполнение за счёт сдвига чара по таблицк 
    }
    for (int i = 13; i > 0; i--){
        matrix[1][i-1] = firstChar++;
    }

    // вывод матрицы с учётом того что у нас 2рая строка перевёрнута
    for (int i = 0; i < 13; i++){
        std::cout << matrix[0][i] << " ";
    }
    std::cout << std::endl;
    for (int i = 13; i > 0; i--){
        std::cout << matrix[1][i-1] << " ";
    }
    std::cout << std::endl;

    // одинарный массив с кругом 
    char arr[26];
    for (int i = 0; i < 13; i++){
        arr[i] = matrix[0][i];
    }
    for (int i = 0; i < 13; i++){
        arr[i+13] = matrix[1][i];
    }
    
    //конвертация в вектор для rotate с char[] не позволяет работать
    std::vector<char> arr1(26);
    for (int i = 0; i < 26; i++){
        arr1[i] = arr[i];
    }

    // вывод сконвертированного массива строки в вектор
    // for(char c : arr1){
    //     std::cout << c << " ";
    // }
    // std::cout << std::endl;

    // проверка одинарного массива
    // for (int i = 0; i < 26; i++){
    //     std::cout << arrl[i];
    // }


    std::cout << std::endl;
    int n;
    std::cout << "Введите натуральное число для смещения матрицы: ";
    std::cin >> n;
    if(n > 0){
        std::cout << std::endl;

        n = n % 26; // если число будет больше 26 надо делить что бы на полученный остаток крутить матрицу, так как больше 26 будет ошибка 
        
        std::cout << "Сдвиг: " << n << std::endl;

        // https://stackoverflow.com/questions/49375472/how-to-rotate-a-dynamic-array-to-the-right
        std::rotate(arr1.rbegin(), arr1.rbegin() + n , arr1.rend());
        
        //проверка сдвига вектора после rotate
        // for(char c : arr1){
        //     std::cout << c << " ";
        // }

        std::cout << std::endl;

        // заполнение матрицы после сдвига
        for (int i = 0; i < 13; i++){
            matrix[0][i] = arr1[i];
        }
        int k = 12;
        for (int i = 0; i < 13; i++){
            k++;
            matrix[1][i] = arr1[k];
        }



        //вывод конечного результата
        for (int i = 0; i < 13; i++){
            std::cout << matrix[0][i] << " ";
        }
        std::cout << std::endl;
        // нижний перевёрнутый
        for (int i = 13; i > 0; i--){
            std::cout << matrix[1][i-1] << " ";
        }
    }
        
    else{
        std::cout << "Введите корректное значение";
        return 1;
    }
    return 0;
}