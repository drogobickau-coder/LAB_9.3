#pragma execution_character_set("utf-8")
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <Windows.h>

using namespace std;

enum ZodiacSign
{
    Aries, Taurus, Gemini, Cancer, Leo, Virgo,
    Libra, Scorpio, Sagittarius, Capricorn, Aquarius, Pisces
};

string zodiacNames[] =
{
    "Aries","Taurus","Gemini","Cancer","Leo","Virgo",
    "Libra","Scorpio","Sagittarius","Capricorn","Aquarius","Pisces"
};

struct Zodiac
{
    string name;
    ZodiacSign sign{};
    int birth[3]{};
};

void Input(Zodiac* arr, int n)
{
    int s;

    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        cout << "\nЛюдина № " << i + 1 << endl;

        cout << "Прізвище та ім'я: ";
        getline(cin, arr[i].name);

        cout << "Знак зодіаку (0-Aries ... 11-Pisces): ";
        cin >> s;
        arr[i].sign = (ZodiacSign)s;

        cout << "День народження (день місяць рік): ";
        cin >> arr[i].birth[0]
            >> arr[i].birth[1]
            >> arr[i].birth[2];

        cin.ignore();
    }
}

void Print(Zodiac* arr, int n)
{
    cout << "\n====================================================\n";
    cout << "| № | Ім'я              | Знак        | Дата       |\n";
    cout << "----------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << "| " << setw(2) << i + 1 << " ";
        cout << "| " << setw(16) << left << arr[i].name;
        cout << "| " << setw(12) << zodiacNames[arr[i].sign];
        cout << "| "
            << arr[i].birth[0] << "."
            << arr[i].birth[1] << "."
            << arr[i].birth[2] << " |\n";
    }

    cout << "====================================================\n";
}

void Sort(Zodiac* arr, int n)
{
    Zodiac temp;

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j].sign > arr[j + 1].sign)
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }

    cout << "\nМасив відсортовано.\n";
}

void SearchByMonth(Zodiac* arr, int n)
{
    int month;
    bool found = false;

    cout << "Введіть номер місяця: ";
    cin >> month;

    cout << "\nЛюди, народжені в цьому місяці:\n";

    for (int i = 0; i < n; i++)
    {
        if (arr[i].birth[1] == month)
        {
            cout << arr[i].name << " "
                << arr[i].birth[0] << "."
                << arr[i].birth[1] << "."
                << arr[i].birth[2] << endl;

            found = true;
        }
    }

    if (!found)
        cout << "Таких людей немає.\n";
}

void SaveToFile(Zodiac* arr, int n)
{
    string filename;

    cout << "Введіть ім'я файлу: ";
    cin >> filename;

    ofstream fout(filename);

    fout << n << endl;

    for (int i = 0; i < n; i++)
    {
        fout << arr[i].name << endl;
        fout << arr[i].sign << endl;
        fout << arr[i].birth[0] << " "
            << arr[i].birth[1] << " "
            << arr[i].birth[2] << endl;
    }

    fout.close();

    cout << "Дані записано у файл.\n";
}

void LoadFromFile(Zodiac*& arr, int& n)
{
    string filename;

    cout << "Введіть ім'я файлу: ";
    cin >> filename;

    ifstream fin(filename);

    if (!fin)
    {
        cout << "Файл не знайдено!\n";
        return;
    }

    fin >> n;
    fin.ignore();

    delete[] arr;
    arr = new Zodiac[n];

    for (int i = 0; i < n; i++)
    {
        getline(fin, arr[i].name);

        int s;
        fin >> s;
        arr[i].sign = (ZodiacSign)s;

        fin >> arr[i].birth[0]
            >> arr[i].birth[1]
            >> arr[i].birth[2];

        fin.ignore();
    }

    fin.close();

    cout << "Дані зчитано з файлу.\n";
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    {
        setlocale(LC_ALL, "uk_UA.UTF-8");
    }
    int n;

    cout << "Введіть кількість людей: ";
    cin >> n;

    Zodiac* arr = new Zodiac[n];

    int choice;

    do
    {
        cout << "\nМеню\n";
        cout << "1 - Введення даних\n";
        cout << "2 - Вивід даних\n";
        cout << "3 - Сортування за знаком зодіаку\n";
        cout << "4 - Пошук за місяцем народження\n";
        cout << "5 - Запис у файл\n";
        cout << "6 - Зчитування з файлу\n";
        cout << "0 - Вихід\n";

        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            Input(arr, n);
            break;

        case 2:
            Print(arr, n);
            break;

        case 3:
            Sort(arr, n);
            break;

        case 4:
            SearchByMonth(arr, n);
            break;

        case 5:
            SaveToFile(arr, n);
            break;

        case 6:
            LoadFromFile(arr, n);
            break;

        case 0:
            break;

        default:
            cout << "Неправильний вибір!\n";
        }

    } while (choice != 0);

    delete[] arr;

    return 0;
}