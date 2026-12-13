#include <iostream>

class Weapon
{
    public:
    virtual void Attack() = 0;
    virtual ~Weapon() = default;
};

class Sword: public Weapon
{
    public:
    void Attack() override
    {
        std::cout << "Sword attack!" << std::endl;
    }
};

class WeaponDecorator : public Weapon
{
    protected:
    Weapon& _weapon;
    public:
    WeaponDecorator(Weapon& weapon) : _weapon(weapon){}
    void Attack() override
    {
        _weapon.Attack();
    } 
};

class FireDecorator: public WeaponDecorator
{
    public:
    FireDecorator(Weapon& weapon) : WeaponDecorator(weapon) {}
    void Attack() override
    {
        WeaponDecorator::Attack();
        std::cout << " + fire damage!" << std::endl; 
    }
};

class PoisonDecorator: public WeaponDecorator
{
    public:
    PoisonDecorator(Weapon& weapon) : WeaponDecorator(weapon) {}
    void Attack() override
    {
        WeaponDecorator::Attack();
        std::cout << " + poison damage!" << std::endl; 
    }
};

int main()
{
    Sword sword;

    FireDecorator firesword(sword);
    firesword.Attack();
std::cout << "--------------------------" << std::endl;
    PoisonDecorator poisonsword(sword);
    poisonsword.Attack();
std::cout << "--------------------------" << std::endl;
    PoisonDecorator fireandpoisonsword(firesword);
    fireandpoisonsword.Attack();


    return 0;
}