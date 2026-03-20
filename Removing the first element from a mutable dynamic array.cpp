#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath> 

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

void remove_dynamic_array_head(int** arr, int* logical_size, int* actual_size) 
{
    if (arr == nullptr || *arr == nullptr || logical_size == nullptr || actual_size == nullptr || *logical_size <= 0) 
    {
        std::cerr << "Ошибка: Невозможно удалить элемент из пустого массива или некорректные параметры." << std::endl;
        return;
    }

    bool should_shrink = false;
    if (*actual_size > 1) 
    { 
        if (static_cast<double>(*logical_size - 1) <= static_cast<double>(*actual_size) / 3.0) 
        {
            should_shrink = true;
        }
    }

    if (!should_shrink) 
    {      
        for (int i = 0; i < *logical_size - 1; ++i) 
        {
            (*arr)[i] = (*arr)[i + 1];
        }
        (*logical_size)--;
    }

    else 
    {
        int new_actual_size = std::max(1, static_cast<int>(std::floor(static_cast<double>(*actual_size) / 3.0)));
        if (*logical_size - 1 > new_actual_size) 
        {
            new_actual_size = *logical_size - 1;
        }

        int* new_arr = new int[new_actual_size];

        std::copy(*arr + 1, *arr + *logical_size, new_arr);

        delete[] * arr;

        *arr = new_arr;
        *actual_size = new_actual_size;

        (*logical_size)--;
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

    char user_response;
    std::cout << "\n--- Удаление элементов ---" << std::endl;

    while (logical_size > 0) 
    { 
        std::cout << "Желаете удалить первый элемент? (да/нет): ";
        std::cin >> user_response;

        if (user_response == 'д' || user_response == 'Д' || user_response == 'd' || user_response == 'D') 
        {
            remove_dynamic_array_head(&dynamic_arr, &logical_size, &actual_size);
            std::cout << "Массив после удаления:" << std::endl;
            print_dynamic_array(dynamic_arr, logical_size, actual_size);
            std::cout << "Фактический размер: " << actual_size << ", Логический размер: " << logical_size << std::endl;

            if (logical_size == 0) 
            {
                std::cout << "\nМассив пуст. Удалять больше нечего." << std::endl;
                break; 
            }
        }
        else if (user_response == 'н' || user_response == 'Н' || user_response == 'n' || user_response == 'N') 
        {
            std::cout << "\nВы выбрали не удалять элементы." << std::endl;
            break;
        }

        else 
        {
            std::cout << "Некорректный ввод. Пожалуйста, введите 'да' или 'нет'." << std::endl;
        }
    }

    std::cout << "\n--- Завершение работы ---" << std::endl;
    std::cout << "Окончательное состояние массива:" << std::endl;
    print_dynamic_array(dynamic_arr, logical_size, actual_size);
    std::cout << "Фактический размер: " << actual_size << std::endl;
    std::cout << "Логический размер: " << logical_size << std::endl;
    std::cout << "До свидания!" << std::endl;

    delete[] dynamic_arr;
    dynamic_arr = nullptr;

    return 0;
}