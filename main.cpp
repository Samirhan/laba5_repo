#include <iostream>
#include <windows.h>
#include <memory>

using namespace std;


class Base {
protected:
    int id;
public:
    Base() {
        cout << "Base()" << endl;
        id = 0;
    }

    Base(Base *other) {
        cout << "Base(Base* other)" << endl;
        if (other != nullptr) {
            id = other->id;
        } else {
            id = -1;
        }
    }

    Base(Base &other) {
        cout << "Base(Base& other)" << endl;
        id = other.id;
    }


    ~Base() {
        cout << "~Base()" << endl;
    }

    void nonVirtual() {
        cout << "Base::nonVirtual()" << endl;
    }

    virtual void virtualMethod() {
        cout << "Base::virtualMethod()" << endl;
    }

    // не виртуальный метод вызывает не виртуальный
    void callNonVirtualFromBase() {
        cout << "Base::callNonVirtualFromBase";
        nonVirtual();
    }

    // не виртуальный метод вызывает виртуальный
    void callVirtualFromBase() {
        cout << "Base::callVirtualFromBase ";
        virtualMethod();
    }

    virtual string classname() const {
        return "Base";
    }



    virtual bool isA(const string &name) const {
        return name == "Base";
    }

    int getId() const { return id; }
    void setId(int value) { id = value; }
};

class Desc : public Base {
protected:
    bool prikol;
public:
    Desc() {
        cout << "Desc()"<< endl;
        prikol = true;
        id = 100;
    }

    Desc(Desc *other) : Base(other) {
        cout << "Desc(Desc* other)" << endl;
    }

    Desc(Desc &other) : Base(other) {
        cout << "Desc(Desc& other)" << endl;
    }

    ~Desc() {
        cout << "~Desc()" << endl;
    }

    //перекрывает не виртуальный?
    void nonVirtual() {
        cout << "Desc::nonVirtual()" << endl;
    }


    void virtualMethod() override {
        cout << "Desc::virtualMethod()" << endl;
    }

    void onlyInDesc() {
        cout << "Desc::onlyInDesc()" << endl;
        cout << prikol << endl;
    }

    string classname() const override {
        return "Desc";
    }

    bool isA(const string &name) const override {
        return name == "Desc" || Base::isA(name);
    }
};




void func1(Base obj) {
    cout << "func1(Base obj), " << " classname=" << obj.classname() << endl;
    // тут динамик каст не сработает, так как даже если бейс(деск) передаем то он обрезается до бейс
}

void func2(Base *obj) {
    cout << "func2(Base* obj)" << endl;
    if (!obj) return;

    cout << "  obj->classname() = " << obj->classname() << endl;

    if (obj->isA("Desk")) {
        Desc *d = static_cast<Desc*>(obj);
        d->onlyInDesc();
    }



    // Desc *d = dynamic_cast<Desc*>(obj);
    // if (d) {
    //     cout << "  Это Desc" << endl;
    //     d->onlyInDesc();
    // } else {
    //     cout << "  Это не Desc" << endl;
    // }


}

void func3(Base &obj) {
    cout << "func3(Base& obj)" << " classname=" << obj.classname() << endl;


    Desc *d = dynamic_cast<Desc*>(&obj);
    if (d) {
        cout << "  Это Desc " << endl;
        d->onlyInDesc();
    } else {
        cout << "  Это не Desc" << endl;
    }
}





Base func1() {
    Base b;
    return b;
}

Base* func2() {
    Base b;
    return &b;   //указатель виснет
}

Base& func3() {
    Base b;
    return b;   //остается только ссылка, объекта нет
}

Base func4() {
    Base *p = new Base;
    return *p;     //копия, а р создается и не удаляется
}


Base* func5() {
    Base *p = new Base;
    return p;
}



Base& func6() {
    Base *p = new Base;
    return *p;    //пропадает указатель, никак больше не удалить
}



void useUnique(unique_ptr<Base> ptr) {
    cout << "\nuseUnique()" << endl;
    if (ptr) ptr->virtualMethod();
    // по выходу из функции объект будет удалён
}

void useShared(shared_ptr<Base> ptr) {
    cout << "use_count=" << ptr.use_count() << endl;
    if (ptr) ptr->virtualMethod();
}


unique_ptr<Base> makeUniqueDesc() {
    cout << "\nmakeUniqueDesc()" << endl;
    return unique_ptr<Base>(new Desc());
}

shared_ptr<Base> makeSharedDesc() {
    cout << "\nmakeSharedDesc()" << endl;
    return shared_ptr<Base>(new Desc());
}





int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Base base = func4();

//    {
//        Base* p = new Desc();
//        delete p;
//    }


//    {
//        Desc d;
//        d.nonVirtual();
//        d.callNonVirtualFromBase();
//    }


//    {
//        Desc d;
//        d.virtualMethod();
//        d.callVirtualFromBase();
//    }


//    {
//        Desc d;
//        Base* pb = &d;
//        Desc* pd = &d;
//
//        pb->nonVirtual();
//
//        pd->nonVirtual();
//    }


//    {
//        Desc d;
//        Base* pb = &d;
//        Desc* pd = &d;
//
//        pb->virtualMethod();
//
//        pd->virtualMethod();
//    }


//    // 3 функции
//    Base b1;
//    Base * b2 = new Desc();
//
//    // передаем по значению / ссылке / указателю
//    cout << endl;
//    func1(b1);
//    cout << endl;
//    func2(b2);
//    cout << endl;
//    func3(b1);
//
//    delete b2;

////опасное приведение типов

//    Base b;
//    Desc d;
//
//    Base* pb = new Base();
//    Base* pd = &d;
//
//    cout << endl;
//
//    Desc* bad = (Desc*)pb;
//    bad->onlyInDesc(); // неправильно
//
//    cout << endl;
//    // с проверкой - норм
//    if (pd->isA("Desc")) {
//        Desc* good = static_cast<Desc*>(pd);
//        good->onlyInDesc();
//    }
//
//    if (!pb->isA("Desc")) {
//        cout << "  pb->isA(\"Desc\") == false, приведение делать нельзя\n";
//    }
//
//    delete pb;
//    delete pd;




    // 6 функций
//
//    cout << "func1: static, возврат по значению" << endl;
//    {
//        Base b1 = func1(); // из функции возвращается копия
//    }
//    cout << endl;
//
//
//
//    cout << "func2: static, возврат указателя" << endl;
//    {
//        Base* p2 = func2();
//        // delete p2; - ошибка, это статик объект
//
//    }
//    cout << endl;
//
//
//
//    cout << "func3: static, возврат ссылки" << endl;
//    {
//        Base& r3 = func3();
//        // delete &r3 - ошибка, это static-объект
//    }
//    cout << endl;
//
//
//
//    cout << "func4: new, возврат по значению (утечка)" << endl;
//    {
//        Base b4 = func4();
//        // исходный new Base внутри func4 потерян, delete сделать уже нельзя
//    }
//    cout << endl;
//
//    cout << "func5: new, возврат указателя" << endl;
//    {
//        Base* p5 = func5();
//        delete p5; // обязателен delete, иначе утечка
//    }
//    cout << endl;
//
//    cout << "func6: new, возврат ссылки" << endl;
//    {
//        Base& r6 = func6();
//        delete &r6; // удаляем объект, созданный в func6
//    }
//    cout << endl;


//указатели

//    {
//        unique_ptr<Base> up(new Base());
//        up->virtualMethod();
//    }


//    {
//        unique_ptr<Base> up(new Desc());
//        useUnique(move(up));
//        cout << "После useUnique"<< endl;
//    }



//    {
//        unique_ptr<Base> up = makeUniqueDesc();
//        useUnique(move(up));
//        cout << "После useUnique"<< endl;
//    }
//
//
//    {
//        shared_ptr<Base> sp = makeSharedDesc();
//        cout << "use_count = " << sp.use_count() << endl;
//
//        useShared(sp); // копия shared_ptr, счётчик возрастает на время вызова
//        cout << "use_count = " << sp.use_count() << endl;
//
//    }

    //
    // Base* p = new Desc();
    //
    // func2(p);


    return 0;
}
