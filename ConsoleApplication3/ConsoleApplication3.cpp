#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <locale.h>
#include <windows.h>
#include <stdlib.h>

using namespace std;


// Абстрактный базовый класс Animal
class Animal {
protected:
    string name;

public:
    Animal(const string& name) : name(name) {
        cout << "Создан объект Animal: " << name << endl;
    }

    // Чисто виртуальная функция
    virtual void move() = 0;

    // Виртуальная функция с реализацией по умолчанию
    virtual void makeSound() {
        cout << name << " издает неизвестный звук" << endl;
    }

    // Виртуальный деструктор
    virtual ~Animal() {
        cout << "Уничтожен объект Animal: " << name << endl;
    }
};

// Класс Cat
class Cat : public Animal {
public:
    Cat(const string& name) : Animal(name) {}

    void makeSound() override {
        cout << name << " говорит мяу" << endl;
    }

    void move() override {
        cout << name << " крадется бесшумно" << endl;
    }

    ~Cat() override {
        cout << "Уничтожен объект Cat: " << name << endl;
    }
};

// Класс Dog
class Dog : public Animal {
private:
    string breed;

public:
    Dog(const string& name, const string& breed) : Animal(name), breed(breed) {
        cout << "Для " << name << " Установлена порода: " << breed << endl;
    }

    void makeSound() override {
        cout << name << " (порода: " << breed << ") говорит Гав-гав" << endl;
    }

    void move() override {
        cout << name << " бегает за мячом" << endl;
    }

    ~Dog() override {
        cout << "Уничтожен объект Dog: " << name << " (порода: " << breed << ")" << endl;
    }
};

// Класс Bird
class Bird : public Animal {
private:
    bool canFly;

public:
    Bird(const string& name, bool canFly) : Animal(name), canFly(canFly) {
        cout << "Создан объект Bird, может летать: " << (canFly ? "да" : "нет") << endl;
    }

    void makeSound() override {
        cout << name << " чирикает: Чик-чирик" << endl;
    }

    void move() override {
        if (canFly) {
            cout << name << " парит в небе" << endl;
        }
        else {
            cout << name << " прыгает по земле" << endl;
        }
    }

    ~Bird() override {
        cout << "Уничтожен объект Bird: " << name << endl;
    }
};

// Функция для демонстрации полиморфизма
void animalShow(Animal * animal) {
    if (animal) {
        animal->makeSound();
        animal->move();
        cout << "------------------------" << endl;
    }
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    cout << "Создание объектов: " << endl;
    // Создаем вектор умных указателей (автоматическое управление памятью)
    vector<unique_ptr<Animal>> animals;

    // Заполняем вектор объектами разных классов
    animals.push_back(make_unique<Cat>("Мурка"));
    animals.push_back(make_unique<Dog>("Бобик", "Овчарка"));
    animals.push_back(make_unique<Dog>("Шарик", "Дворняга"));
    animals.push_back(make_unique<Bird>("Кеша", true));
    animals.push_back(make_unique<Bird>("Страус", false));
    animals.push_back(make_unique<Cat>("Барсик"));

    cout << "------------------------" << endl;

    // Проходим по всем объектам и вызываем animalShow
    for (const auto& animal : animals) {
        animalShow(animal.get());
    }

    cout << "Удаление объектов: " << endl;
    // Умные указатели автоматически освободят память при выходе из области видимости

    return 0;
}

