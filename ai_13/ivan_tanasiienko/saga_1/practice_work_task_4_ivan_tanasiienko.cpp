#include<iostream>

// Критерій 17: використано вказівники
float sum(float* nums, int count)
{
    // Критерій 12: використано рекурсивну функцію 
    if (count == 0)
        return 0;
    return *nums + sum(nums + 1, count - 1);
}

int main()
{
    // Критерій 2: використана дійсна змінна
    float nums[5];
    
    int i = 0;

    // Критерій 8: використаний do while цикл
    do
    {
        std::cout << i + 1 << ": ";
        std::cin >> nums[i];
        i++;
    } while (i < 5);

    float average = sum(nums, 5) / 5;
    std::cout << "Середнє арифметичне 5 дробових чисел: " << average << std::endl;
    return 0;
}
