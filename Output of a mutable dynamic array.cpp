#include <iostream>
#include <vector>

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

int main() 
{
    int actual_size;
    int logical_size;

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

    int* dynamic_arr = new int[actual_size];

    std::cout << "Введите " << logical_size << " элементов массива (целые числа):" << std::endl;

    for (int i = 0; i < logical_size; ++i) 
    {
        std::cout << "Элемент " << i << ": ";
        std::cin >> dynamic_arr[i];
    }

    std::cout << "\nПолученный массив:" << std::endl;
    print_dynamic_array(dynamic_arr, logical_size, actual_size);

    delete[] dynamic_arr;

    return 0;
}