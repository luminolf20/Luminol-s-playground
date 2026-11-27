#include <algorithm>
#include <memory>

template <typename T, typename A = std::allocator<T>>
class vector // Создание класса с  названием 'vector'
{
    // Задаём переменные для вектора
    A alloc;
    int sz;    // Размер вектора (количество элементов в нём)
    T *elem;   // Указатель на первый элемент массива указанным пользователем типа (элементы в памяти храняться последовательно)
    int space; // Количество элементов + свободное место для новых элементов (выделенный размер)

public:
    vector<T, A>() : sz{0}, elem{nullptr}, space{0} {} // Конструктор создания полностью пустого вектора

    // Констуктор создания с размером | создаёт 'пустой' вектор с размером вектора,
    // равному введённому пользователем занчению 's', предварительно резервируя 's' ячеек памяти
    explicit vector<T, A>(int s) : sz{s}, elem{alloc.allocate(s)}, space{s}
    {   // Цикл для заполнения элемментов вектора 'пустыми значениями', нулями
        for (int i = 0; i < s; ++i)
        {
            alloc.construct(&elem[i], T());
        }
    }

    ~vector<T, A>()  // Деструктор
    {
        for (int i = 0; i < sz; ++i)
        {
            alloc.destroy(&elem[i]);
        }
        alloc.deallocate(elem, space);
    } // Особождает динмическую память (кучу/heap) от вектора
    vector<T, A>(const vector &a) : sz{a.sz}, elem{alloc.allocate(a.sz)}, space{a.sz}  // Конструктор копирования
    {
        for (int i = 0; i < a.sz; ++i)
        {
            alloc.construct(&elem[i], a.elem[i]);
        } // Поэлементное копирование значений в новый вектор
    }

    vector(vector &&a) : sz{a.sz}, elem{a.elem}, space{a.space}  // Конструктор перемещения
    {
        a.sz = 0;
        a.space = 0;
        a.elem = nullptr;
    } // Обнуление старого вектора

    vector<T, A> operator=(const vector &a)
    {
        // Проверка на самоприсваивание
        if (this == &a)
        {
            return *this;
        }

        if (a.sz <= space) // Памяти достаточно, новая не нужна
        {
            for (int i = 0; i < sz; ++i)
            {
                alloc.destroy(&elem[i]);
            }
            for (int i = 0; i < a.sz; ++i)
            {
                alloc.construct(&elem[i], a.elem[i]);
            }
            sz = a.sz;
            return *this;
        }

        T *p = alloc.allocate(a.sz); // Выделение новой памяти
        for (int i = 0; i < a.sz; i++)
        {
            alloc.construct(&p[i], a.elem[i]); // Копирование значений
        }

        // Уничтожение старых элементов и освобождение памяти
        for (int i = 0; i < sz; ++i)
        {
            alloc.destroy(&elem[i]);
        }

        alloc.deallocate(elem, space);     // Удаление старых значений
        space = sz = a.sz; // Утсановка нового размера вектора
        elem = p;          // Меняем указатель | Указывал на старые данные, будет на новые

        return *this;
    };
    // Получаем вектор с такими же значениями, но находящимися под другим указателем

    vector<T, A> &operator=(vector &&a) noexcept      // Оператор присваивания перемещением
    {
        if (this == &a)
        {
            return *this;
        }

        for (int i = 0; i < sz; ++i)
        {
            alloc.destroy(&elem[i]);
        }
        alloc.deallocate(elem, space);

        sz = a.sz;        // Делаем новому вектору такой же размер
        elem = a.elem;
        space = a.space;

        a.sz = 0;         // Обнуляем старый размер
        a.elem = nullptr; // Обнуляем старый указатель
        a.space = 0;
        return *this;
    }

    T &operator[](int n) { return elem[n]; }             // Оператор для неконстантных векторов
    const T &operator[](int n) const { return elem[n]; } // Оператор для константных векторов

    int size() const { return sz; }     // Функция, позволяющая узнать размер (количество элементов) вектора
    int capacity() const { return space; } // Функция, возвращающая резерв памяти вектора

    void reserve(int newalloc) // Функция, создающая(резервирующая) память для новых элементов
    {
        if (newalloc <= this->space) // проверка на неувеличение размера
        {
            return;
        }

        T *p = alloc.allocate(newalloc); // Выделение новой памяти
        for (int i = 0; i < sz; ++i)
        {
            alloc.construct(&p[i], elem[i]);
        } // Цикл копирования элементов
        for (int i = 0; i < sz; ++i)
        {
            alloc.destroy(&elem[i]);
        }
        alloc.deallocate(elem, space); // Освобождение старой памяти
        elem = p;
        space = newalloc;
    }
    
    void resize(int newsize)    // Функция, меняющая размер вектора
    {
        reserve(newsize);
        for (int i = sz; i < newsize; ++i)
        {
            alloc.construct(&elem[i], T());
        }
        for (int i = newsize; i < sz; ++i)
        {
            alloc.destroy(&elem[i]);
        }
        sz = newsize;
    }
    
    void push_back(const T& d)
    {
        // Если запас места отсутствует, то добавить 8 ячеек
        if (space == 0) 
        {
            reserve(8);
        }
        // Иначе если размер равен запасу, то увеличить запас вдвое 
        else if (sz == space)
        {
            reserve(2 * space);
        }

        alloc.construct(&elem[sz], d); // Резервирование памяти
        ++sz; // Увеличение размера // Функция, запихивающая данные в вектор
    }

    void pull_back()
    {
        if (sz > 0) // Провекра на наличие элементов
        {
            --sz;                      // Уменьшение размера, т.к. элемент был вытащен
            alloc.destroy(&elem[sz]);  // Уничтожаем последний элемент вектора из вектора
        }
    }

    // Итератор начал
    T* begin() { return elem; }
    const T* begin() const { return elem; }

    // Итератор конца
    T* end() { return elem + sz; }
    const T* end() const { return elem + sz; }
};