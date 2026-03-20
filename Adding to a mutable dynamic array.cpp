#include <iostream>
#include <vector>
#include <algorithm>

void print_dynamic_array(int* arr, int logical_size, int actual_size) 
{
    if (arr == nullptr || logical_size < 0 || actual_size < 0 || logical_size > actual_size) 
    {
        std::cerr << "Ошибка: Некорректные параметры для динамического массива." << std::endl;
        return;
    }

    for (int i = 0; i < actual_size; ++i) 
    {
        if (i < logical_size) 
        {
            std::cout << arr[i];
        }
        else 
        {
            std::cout << "_";
        }
        if (i < actual_size - 1) 
        {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
}

void append_to_dynamic_array(int** arr, int* logical_size, int* actual_size, int value) 
{
    if (arr == nullptr || logical_size == nullptr || actual_size == nullptr) 
    {
        std::cerr << "Ошибка: Некорректные указатели для добавления в динамический массив." << std::endl;
        return;
    }

    if (*logical_size < *actual_size) 
    {
        (*arr)[*logical_size] = value; 
        (*logical_size)++;           
    }

    else 
    {
        int new_actual_size = (*actual_size == 0) ? 1 : *actual_size * 2;

        int* new_arr = new int[new_actual_size];

        if (*arr != nullptr)
        {
            std::copy(*arr, *arr + *logical_size, new_arr);
            delete[] * arr;

            *arr = new_arr;
            *actual_size = new_actual_size;

            (*arr)[*logical_size] = value;
            (*logical_size)++;
        }
    }
}

int main() 
{
    int actual_size;
    int logical_size;
    int* dynamic_arr = nullptr;

    std::cout << "--- Инициализация массива ---" << std::endl;
    std::cout << "Введите фактический размер массива (максимальное количество элементов): ";
    std::cin >> actual_size;

    if (actual_size <= 0) 
    {
        std::cerr << "Ошибка: Фактический размер должен быть положительным числом." << std::endl;
        return 1;
    }

    std::cout << "Введите логический размер массива (количество добавленных элементов, не более " << actual_size << "): ";
    std::cin >> logical_size;

    if (logical_size < 0 || logical_size > actual_size) 
    {
        std::cerr << "Ошибка: Логический размер должен быть в диапазоне от 0 до " << actual_size << "." << std::endl;
        return 1;
    }

    if (actual_size > 0) 
    {
        dynamic_arr = new int[actual_size];
    }

    std::cout << "Введите " << logical_size << " элементов массива (целые числа):" << std::endl;
    for (int i = 0; i < logical_size; ++i) 
    {
        std::cout << "Элемент " << i << ": ";
        std::cin >> dynamic_arr[i];
    }

    std::cout << "\n--- Текущее состояние массива ---" << std::endl;
    print_dynamic_array(dynamic_arr, logical_size, actual_size);

    int new_element;
    const int EXIT_VALUE = 0;

    std::cout << "\n--- Добавление элементов ---" << std::endl;
    std::cout << "Введите элементы для добавления (введите " << EXIT_VALUE << " для завершения):" << std::endl;

    while (true) 
    {
        std::cout << "Введите элемент для добавления: ";
        std::cin >> new_element;

        if (new_element == EXIT_VALUE) 
        {
            break;
        }

        append_to_dynamic_array(&dynamic_arr, &logical_size, &actual_size, new_element);
        std::cout << "Массив после добавления '" << new_element << "':" << std::endl;
        print_dynamic_array(dynamic_arr, logical_size, actual_size);
    }

    std::cout << "\n--- Завершение работы ---" << std::endl;
    std::cout << "Финальное состояние массива:" << std::endl;
    print_dynamic_array(dynamic_arr, logical_size, actual_size);
    std::cout << "Фактический размер: " << actual_size << std::endl;
    std::cout << "Логический размер: " << logical_size << std::endl;
    std::cout << "До свидания!" << std::endl;

    delete[] dynamic_arr;
    dynamic_arr = nullptr;

    return 0;
}