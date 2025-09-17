#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iterator>
#include <cwctype>

bool oneTest(std::wstring FIO){
    // Самое трудное, тут проблемы с котировками
    // https://stackoverflow.com/questions/62529212/how-can-i-use-russian-language-in-stdwstring
    // https://learn.microsoft.com/ru-ru/cpp/cpp/char-wchar-t-char16-t-char32-t?view=msvc-170

    for (wchar_t letter : FIO){
        if (!(
            (letter >= L'A' && letter <= L'Я')|| 
            (letter >= L'а' && letter <= L'я')|| 
            letter == L'Ё'|| 
            letter == L'ё'|| 
            letter == L' '|| 
            letter == L'-'
        )){
            return false;
        }
    }
    return true;
}
bool spaces(std::wstring FIO){
    for (size_t i = 0; i < FIO.length() - 1; i++){
        if (FIO[i] == L' ' && FIO[i+1] == L' '){
            return false;
        }
    }
    return true;
}
bool upOneLetter(std::wstring FIO){
    //https://dropcode.ru/thread/kak-razdelit-stroku-na-massiv-slov-po-probelu-v-c
    std::wistringstream buf(FIO);
    std::istream_iterator<std::wstring, wchar_t> begin(buf), end;
    std::vector<std::wstring> array(begin, end);

    // Проверка что бы было больше 2ух слов
    if(array.size() < 2){
        return false;
    }
    else{
        for(std::wstring &word: array){
            if (!((word[0] >= L'А' && word[0] <= L'Я')|| word[0] == L'Ё')){
                return false;
            }
            for (size_t i = 1; i < word.length(); i++){
                if (word[i] == L'-'){
                    if(i+1 >= word.length()){
                        return false;
                    }
                    if ( !((word[i+1] >= L'А' && word[i+1] <= L'Я')|| word[i+1] == L'Ё')){
                        return false;
                    }
                    i++; // переход на следующую букву так как я её проверил выше, если бы её небыло выдавало ошбку прошла проверка а цикл не завершился и счётчик не повысился и не перекинуло на следующюю букву
                }
                else if (!((word[i] >= L'а' && word[i]  <= L'я') || word[i] == L'ё')){
                        return false;
                }  
            }
        }
    }   
    return true;
}
int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    // https://learn.microsoft.com/ru-ru/cpp/cpp/char-wchar-t-char16-t-char32-t?view=msvc-170
    std::wstring FIO;
    std::cout << "Введите ФИО: ";
    // std::cin >> FIO;
    std::getline(std::wcin, FIO);

    // Проверка на пустую строку, начлао и конец с пробела
    if ((FIO.empty() != true) && (FIO.front() != L' ') && (FIO.back() != L' ') ){ 
        // проверка на 2 и более пробелов подряд
        if (spaces(FIO)==false){
            std::cout << "НЕВЕРНО: Ошибка с пробелами";
            return 1;
        }
        else{
            //проверка на буквы тире и пробел
            if (oneTest(FIO)==true){
                // проверка на первую буквы, тире
                if (upOneLetter(FIO) == true){
                    std::cout << "Верно";
                }
                else{
                    std::cout << "НЕВЕРНО: Первые буквы не заглавные или другие заглавные ИЛИ НЕправильное колличество слов";
                    return 1;
                }
            }
            else{
                std::cout << "НЕВЕРНО: Присутствуют недопустимые символы";
                return 1;
            }
        }
    }
    else{
        std::cout << "НЕВЕРНО: Пустая строка или начинется(заканчивается) пробелом";
        return 1;
    }
    return 0;
}
