#include <iostream>
#include <vector>
#include <algorithm>

class InterfaceObserver //Інтерфейс підписника(Батьківський класс)
{
    public:
        virtual void Update(int newHealth) = 0;
        virtual ~InterfaceObserver() = default;
};

class HealthSystem
{
    std::vector<InterfaceObserver*> _observers; //Список підписників
    int _health;
    public:
    HealthSystem(int health) : _health(health){}
    void Attach(InterfaceObserver* observer) //Додає підписника
    {
        _observers.push_back(observer);
    }
    void Detach(InterfaceObserver* observer) //Видаляє підписника
    {
        _observers.erase(std::remove(_observers.begin(), _observers.end(), observer),_observers.end());
    }

    void TakeDamage(int amount) //Отримує шкоду
    {
        _health -=amount;
        Notify();
    }

    private:
    void Notify() // Сповіщає усіх підписників
    {
        for(auto x : _observers)
        {
            x->Update(_health);
        }
    }
};
    class UIObserver : public InterfaceObserver // Підписник 1
    {
        public:
        void Update(int newHealth) override
        {
            std::cout << "New health status: " << newHealth << std::endl;
        }
    };

    class SoundObserver :public InterfaceObserver // Підписник 2
    {
        public:
        void Update(int newHealth) override
        {
            if(newHealth <= 0)
            {
                std::cout << "[Sound of Death]" << std::endl;
            }
            else
            {
                std::cout << "[Sound of bite]" << std::endl;
            }
        }
    };

int main()
{

HealthSystem health(100);
UIObserver ui;
SoundObserver so;
health.Attach(&ui);
health.Attach(&so);
health.TakeDamage(30);


    return 0;
}