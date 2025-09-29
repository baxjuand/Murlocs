//
//  main.cpp
//  TEST2
//
//  Created by David Bayona on 18/05/25.
//
#include <iostream>
#include <format>
#include <string>
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <random>

using namespace std;

class Player;

const float c_critHitValue = 1.5f;
const int c_spAbilityChance = 10;
const int c_moduloAbility = 100;
const float c_oneFloat = 1.0f;
const float c_ceroFloat = 0.0f;
const int c_oneInt = 1;
const int c_ceroInt = 0;
const int c_maxLevelCount = 6;

//Enemy Abilities Damage and Chances
const int c_enemyslapChance = 25;
const int c_enemyWaterJetChance = 15;
const float c_slapDamage = 1.2f;
const float c_waterJetDamage = 1.6f;
const int c_frostChance = 30;
const int c_shockChance = 20;
const float c_blazeDamage = 0.0f;
const float c_frostDamage = 0.0f;
const float c_shockDamage = 0.0f;
const float c_zenithDamage = 2.0f;

//Initial Player Stats
const int c_health = 25;
const int c_maxHealth = 25;
const int c_meleeDamage = 8;
const int c_rangedDamage = 6;
const int c_defence = 5;
const int c_healAmount = 15;

//Stat Increase Multiplier - Player
const float c_incrHealthMultiplier = 1.45f;
const float c_incrMelDmgMultiplier = 1.3f;
const float c_incrRangDmgMultiplier = 1.25f;
const float c_incrDefMultiplier = 1.28f;
const float c_incrHealMultiplier = 1.43f;

//Enemy Stats
const float c_enemyHealth = 12.0f;
const float c_enemyAtkDamage = 6.0f;
const int c_bossHealth = 250;
const int c_bossAtkDamage = 35;

//Stat Increase Multiplier - Enemy
const float c_eHealthIncFactor = 1.3f;
const float c_eAttackIncFactor = 1.2f;

enum class RewardType
{
    Item,
    SpecialAbility,
    StatIncrease,
    MaxValue = 0xff

};

enum class InventoryItems //Enum class to manage inventory items.
{
    Sword = 0,
    Shield,
    Armour,
    Bow,
    Map,
    MaxValue = 0xff //Memory Optimization for the compiler.

};

enum class AbilityType {
    None,
    CriticalHit,
    Blocker,
    LifeSteal,
    RangedAttack,
    WaterJet,
    Slap,
    Blaze,
    Frost,
    Shock,
    Zenith,
    MaxValue = 0xff
};

class Random
{
    
private:
    random_device rd;
    mt19937 engine;
    
public:
    
    Random() : engine(rd()) {}
    
    int getInt(int min, int max)
    {
        uniform_int_distribution<int> distrib(min, max);
        return distrib(engine);
    }
    
    float getFloat(float min, float max)
    {
        std::uniform_real_distribution<float> dist(min, max);
        return dist(engine);
    }
    
};

Random rng;

class Reward
{
  
    RewardType rewardType;
    
public:
    
    Reward(RewardType rType)
    : rewardType(rType) {}
    
    virtual ~Reward()
    {
        
    }
    
    //Getters
    RewardType getType() const { return rewardType; }
    const string& getName () const
    {
        static string name;
        name = "Invalid Reward Type";
        
        switch (rewardType)
        {
            case RewardType::Item:
                name = "Item";
                break;
                
            case RewardType::SpecialAbility:
                name = "Special Ability";
                break;
                
            case RewardType::StatIncrease:
                name = "Stat Increase";
                break;
                
        }
        
        return name;
    }
    

    
};


class SpecialAbility
{
    AbilityType id;
    string name;
    int triggerChance;

public:
    
    

    SpecialAbility(const AbilityType &abilityID, const string &abilityName, int chance)
    : id(abilityID),
    name(abilityName),
    triggerChance(chance) {}
    
    virtual ~SpecialAbility() {};
    
    
    //Enable Special Ability
    bool enableAbility()
    {
         //int value = rand() % c_moduloAbility;
         int value = rng.getInt(c_oneInt, c_moduloAbility);
         if (value <= triggerChance)
         {
             return true;
         }
         
         return false;
    }
    
    virtual float applyEffect() = 0;
    
    
    //Getters
    AbilityType getID() const { return id; }
    const string &getName() const { return name; }
    float getTriggerChance() const { return triggerChance; }


};

//Critical Hit Ability will be tied to the attack command. Will have a possibility of triggering when player attacks.

class CriticalHitAbility : public SpecialAbility, public Reward
{
    float crticalEffectValue;
    
public:
    CriticalHitAbility(float effectValue, int chance)
    : Reward(RewardType::SpecialAbility),
    SpecialAbility(AbilityType::CriticalHit, "Critical Hit", chance),
    crticalEffectValue(effectValue) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            cout << "Critical Hit!!!" << endl;
             return crticalEffectValue;
            
        }
        
        return c_oneFloat;
    }
    
    
    
    
};

//Block Ability will be tied to player receiving damage. Will have a possibility of triggering when player takes damage.

class Block : public SpecialAbility, public Reward
{
  
public:
    Block(int chance)
    : Reward(RewardType::SpecialAbility),
    SpecialAbility(AbilityType::Blocker, "Block", chance) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return c_ceroFloat;
        }
        
        return c_oneFloat;
    }
    
};

class LifeSteal : public SpecialAbility, public Reward
{
private:
    float lifeStealEffectValue;

public:
    LifeSteal(float effectValue, int chance)
    : Reward(RewardType::SpecialAbility),
    SpecialAbility(AbilityType::LifeSteal, "Life Steal", chance),
    lifeStealEffectValue(effectValue) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return lifeStealEffectValue;
        }
        
        return c_ceroFloat;
    }
    
};

class RangedAttack : public SpecialAbility, public Reward
{
  
public:
    RangedAttack(int chance)
    : Reward(RewardType::SpecialAbility),
    SpecialAbility(AbilityType::RangedAttack, "Ranged Attack", chance) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return c_ceroFloat;
        }
        
        return c_oneFloat;
    }
};

class WaterJet : public SpecialAbility
{
private:
    float waterJetDamageValue;
    
public:
    WaterJet(float abilityDamage ,int chance)
    : SpecialAbility(AbilityType::WaterJet, "Water Jet", chance),
    waterJetDamageValue(abilityDamage) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return waterJetDamageValue;
        }
        
        return c_oneFloat;
    }
    
};

class Slap : public SpecialAbility
{
private:
    float slapDamageValue;
    
public:
    Slap(float abilityDamage ,int chance)
    : SpecialAbility(AbilityType::Slap, "Slap", chance),
    slapDamageValue(abilityDamage) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return slapDamageValue;
        }
        
        return c_oneFloat;
    }
    
};

class Blaze : public SpecialAbility
{
private:
    float blazeDamageValue;
    
public:
    Blaze(float abilityDamage ,int chance)
    : SpecialAbility(AbilityType::Blaze, "Blaze", chance),
    blazeDamageValue(abilityDamage) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return blazeDamageValue;
        }
        
        return c_oneFloat;
    }
    
};

class Frost : public SpecialAbility
{
private:
    float frostDamageValue;
    
public:
    Frost(float abilityDamage ,int chance)
    : SpecialAbility(AbilityType::Frost, "Frost", chance),
    frostDamageValue(abilityDamage) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return frostDamageValue;
        }
        
        return c_oneFloat;
    }
    
};

class Shock : public SpecialAbility
{
private:
    float shockDamageValue;
    
public:
    Shock(float abilityDamage ,int chance)
    : SpecialAbility(AbilityType::Shock, "Shock", chance),
    shockDamageValue(abilityDamage) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return shockDamageValue;
        }
        
        return c_oneFloat;
    }
    
};

class Zenith : public SpecialAbility
{
private:
    float zenithDamageValue;
    
public:
    Zenith(float abilityDamage ,int chance)
    : SpecialAbility(AbilityType::Zenith, "Zenith", chance),
    zenithDamageValue(abilityDamage) {}
    
    float applyEffect()
    {
        if (enableAbility())
        {
            return zenithDamageValue;
        }
        
        return c_oneFloat;
    }
    
};


class Enemy
{
protected:
    int health;
    int maxHealth;
    int atkDamage;
    
public:
    //Parametrized Constructor
    Enemy(int e_health, int e_atkDamage)
    :health(e_health),
    atkDamage(e_atkDamage),
    maxHealth(e_health)
    {
        //cout << "Enemy Spawned" << endl;
    }
    
    
    void takeDamage(float damage)
    {
        cout << "Enemy receives " << damage << " damage points!" << endl;
        
        health -= damage;
        
        if (health < c_ceroInt)
        {
            health = c_ceroInt;

        }
        
        cout << "Enemy Health: " << health << endl;
    }
    
    float attack()
    {
        float totalDamage = atkDamage;
        
        int attackIndex = rng.getInt(1, c_moduloAbility);
            
        if (attackIndex <= c_enemyWaterJetChance)
        {
            WaterJet waterJet(c_waterJetDamage, c_moduloAbility);
            totalDamage *= waterJet.applyEffect();
            cout << "The enemy uses Water Jet! Damage: " << totalDamage << endl;
            
        }
            
        else if (attackIndex <= c_enemyslapChance)
        {
            Slap slap(c_slapDamage, c_moduloAbility);
            totalDamage *= slap.applyEffect();
            cout << "The enemy uses Slap! Damage: " << totalDamage << endl;
            
        }
        

        
        return totalDamage;
    }
    
    
    //Getters
    int getHealth() { return health;}
    int getMaxHealth() {return maxHealth;}
    int getDamage() { return atkDamage;}
};

class MurlocBoss : public Enemy
{
private:
    bool isZenithReady = false;
    bool blazeCounter = false;
    bool frostCounter = false;
    bool shockCounter = false;
    
public:
    MurlocBoss(int bossHealth, int bossAtkDamage)
    :Enemy(bossHealth, bossAtkDamage)
    {
        //cout << "Boss Spawned" << endl;
    }
    
    void takeDamage(float damage)
    {
        cout << "Boss receives " << damage << endl;
        
        health -= damage;
        
        if (health < c_ceroInt)
        {
            health = c_ceroInt;

        }
        
        cout << "Boss Health: " << health << endl;
        cout << "-----------------------" << endl;
    }
    
    int attack()
    {
        float totalDamage = atkDamage;
        
        int attackIndex = rng.getInt(1, c_spAbilityChance);
        
        if (isZenithReady)
        {
            Zenith zenith(c_zenithDamage, c_moduloAbility);
            totalDamage *= zenith.applyEffect();
            isZenithReady = false;
            shockCounter = false;
            frostCounter = false;
            blazeCounter = false;
            cout << "The boss uses the special abilty Zenith! Damage: " << totalDamage << endl;
        }
        
        else
        {
            
            if (attackIndex <= c_shockChance )
            {
                Shock shock(c_shockDamage, c_moduloAbility);
                totalDamage *= shock.applyEffect();
                shockCounter = true;
                cout << "The boss uses Shock! Damage: " << totalDamage << endl;
                
            }
            
            else if (attackIndex <= c_frostChance)
            {
                Frost frost(c_frostDamage, c_moduloAbility);
                totalDamage *= frost.applyEffect();
                frostCounter = true;
                cout << "The enemy uses Frost! Damage: " << totalDamage << endl;
                
            }
            
            else
            {
                Blaze blaze(c_blazeDamage, c_moduloAbility);
                totalDamage *= blaze.applyEffect();
                blazeCounter = true;
                cout << "The enemy uses Blaze! Damage: " << totalDamage << endl;
                
            }
            
            
            isZenithReady = shockCounter && frostCounter && blazeCounter;
            
            
        }
        cout << "-----------------------" << endl;
        
        return totalDamage;
    }
    
    
};

class Player
{

public:
    
    //Constructors
    //Default Constructor
    Player() : maxHealth(c_maxHealth), health(c_health), meleeDamage(c_meleeDamage), rangedDamage(c_rangedDamage), defence(c_defence), healAmount(c_healAmount) { cout << "Default Player created" << endl; }

    //Parametrized Constructor
    Player(int _maxHealth, int _health, int _meleeDamage, int _rangedDamage, int _defence, int _healAmount)
    : maxHealth(_maxHealth), health(_health), meleeDamage(_meleeDamage), rangedDamage(_rangedDamage), defence(_defence), healAmount(_healAmount)
    { cout << "Player created" << endl; }
    
    //Destructor
    ~Player(){}
    
    //Methods
    
    void printStats()
    {
        cout << "Health: " << health << endl;
        cout << "Melee Damage: " << meleeDamage << endl;
        cout << "Ranged Damage: " << rangedDamage << endl;
        cout << "Defense: " << defence << endl;
        cout << "-----------------------" << endl;
    }
    
    void meleeAttack(Enemy *enemy)
    {
        float toalDamage = meleeDamage;
        
        if (hasCritHit)
        {
            CriticalHitAbility critHit(c_critHitValue, c_spAbilityChance);
            toalDamage *= critHit.applyEffect();
            
            
        }
        
        enemy->takeDamage(toalDamage);
        
        cout << "The enemy takes damage for: " << toalDamage << endl;
        cout << "-----------------------" << endl;
    }
    
    void rangedAttack(Enemy *enemy)
    {
        
        if (hasRangedAttack)
        {
            Block blk(c_spAbilityChance);
            willTakeDamage = static_cast<bool>(blk.applyEffect());
            cout << "The enemy takes ranged damage for: " << rangedDamage << endl;
            cout << "-----------------------" << endl;
    
        }
        
        enemy->takeDamage(getRangedDamage());
    }
    
    void takeDamage(int damage)
    {
        
        if (hasBlock)
        {
            Block blk(c_spAbilityChance);
            
            willTakeDamage = static_cast<bool>(blk.applyEffect());
            
            
            if (!willTakeDamage)
            {
             
                damage = 0.0f;
                cout << "You Blocked the attack!" << endl;
                cout << "You receive " << damage << " damage points!" << endl;
                cout << "-----------------------" << endl;
                willTakeDamage = true;
                return;
                
            }
        }
        

        cout << "You receive " << damage << " damage points!" << endl;
        cout << "-----------------------" << endl;
        
        health -= damage;
        if (health < c_ceroInt)
        {
            health = c_ceroInt;

        }
        
        cout << "Health: " << health << endl;
        
        willTakeDamage = true;
    }
    
    void heal(int amount)
    {
        cout << "You heal for " << amount << " HP" << endl;
        
        health += amount;
        if(health > maxHealth)
        {
            health = maxHealth;
        }
        
        cout << "Health: " << health << endl;
        cout << "-----------------------" << endl;
    }
    
    void addItem(InventoryItems item)
    {
        items.push_back(item);
        cout << "You recieve: " << printItemName(item) << endl;
        cout << "-----------------------" << endl;
    }
    
    //Getters
    int getHealth() {return health;}
    int getMaxHealth() {return maxHealth;}
    int getMeleeDamage() {return meleeDamage;}
    int getRangedDamage() {return rangedDamage;}
    int getDefence() {return defence;}
    int getHealAmount() {return healAmount;}
    bool getHasCrit() {return hasCritHit;}
    bool getHasBlock() {return hasBlock;}
    bool getHasRangedAttck() {return hasRangedAttack;}
    bool getHasLifeStl() {return hasLifeSteal;}
    
    
    //Setters
    
    void setHealth(int amount)
    {
        health = amount;
    }
    void setMaxHealth(int newMaxHealth)
    {
        maxHealth = newMaxHealth;
        health = newMaxHealth;
    }
    void setMeleeDamage(int newMeleeDamage)
    {
        meleeDamage = newMeleeDamage;
    }
    void setRangedDamage(int newRangedDamage)
    {
        rangedDamage = newRangedDamage;
    }
    void setDefense(int newDefense)
    {
        defence = newDefense;
    }
    
    void setHealAmount(int newHealAmount)
    {
        healAmount = newHealAmount;
    }
    
    void acqCrit(bool hasCrit)
    {
        cout << "Critical Hit Acquired!" << endl;
        hasCritHit = hasCrit;
    }
    void acqBlock(bool hasBlk)
    {
        cout << "Block Acquired!" << endl;
        hasBlock = hasBlk;
    }
    void acqLifeSteal(bool hasLfSteal)
    {
        cout << "Life Steal Acquired!" << endl;
        hasLifeSteal = hasLfSteal;
    }
    void acqRangedAttack(bool hasRangdAttck)
    {
        cout << "Ranged Attack Acquired!" << endl;
        hasRangedAttack = hasRangdAttck;
    }
    
protected:
    
    const string& printItemName (InventoryItems item) const
    {
        static string name;
        name = "Invalid Item";
        
        switch (item)
        {
            case InventoryItems::Sword:
                name = "a Sword!";
                break;
                
            case InventoryItems::Shield:
                name = "a Shield!";
                break;
                
            case InventoryItems::Armour:
                name = "an Armour!";
                break;
                
            case InventoryItems::Bow:
                name = "a Bow!";
                break;
                
            case InventoryItems::Map:
                name = "a Map!";
                break;
        }
        
        return name;
    }


private:
    int health;
    int maxHealth;
    int meleeDamage;
    int rangedDamage;
    int defence;
    int healAmount;
    bool hasCritHit = false;
    bool hasBlock = false;
    bool hasLifeSteal = false;
    bool hasRangedAttack = false;
    bool willTakeDamage = true;
    vector<InventoryItems> items;
    
};

class Item : public Reward
{
    InventoryItems item;
    string name;

public:

    Item(InventoryItems invItem, string itemName)
    : Reward(RewardType::Item),
      item(invItem),
      name(itemName) {}
    
    //Getters
    InventoryItems getItemType() const { return item; }
    string getName() const { return name; }
    
    //Methods
    void applyRewards(Player *playerToReward)
    {
        //playerToReward
    }
    
    Item getItemDeatils(InventoryItems type)
    {
        switch (type)
        {
            case InventoryItems::Sword: return Item(InventoryItems::Sword, "Sword");
            case InventoryItems::Shield: return Item(InventoryItems::Shield, "Shield");
            case InventoryItems::Armour: return Item(InventoryItems::Armour, "Armour");
            case InventoryItems::Bow: return Item(InventoryItems::Bow, "Bow");
            
            default: return Item(InventoryItems::MaxValue, "Unknown Item");
                
        }
    }

};

class StatIncrease : public Reward
{
    
public:
    
    StatIncrease()
    : Reward(RewardType::StatIncrease)
    {}
    
    ~StatIncrease(){}
    
    //Increase Player Stats
    
    
    void increaseStats(Player *playerToReward)
    {
        cout << "Stats Increased!" << endl;
        
        int maxHealth = playerToReward->getMaxHealth();
        int healthIncrease = maxHealth * c_incrHealthMultiplier;
        playerToReward->setMaxHealth(healthIncrease);
        playerToReward->setHealth(playerToReward->getMaxHealth());
        
        cout << "Health: " << healthIncrease << endl;
        
        int defense = playerToReward->getDefence();
        int defenseIncrease = defense * c_incrDefMultiplier;
        playerToReward->setDefense(defenseIncrease);
        
        cout << "Defense: " << defenseIncrease << endl;
        
        int meleeDamage = playerToReward->getMeleeDamage();
        int meleeDamageIncrease = meleeDamage * c_incrMelDmgMultiplier;
        playerToReward->setMeleeDamage(meleeDamageIncrease);
        
        cout << "Melee Damage: " << meleeDamageIncrease << endl;
        
        int rangedDamage = playerToReward->getRangedDamage();
        int rangedDamageIncrease = rangedDamage * c_incrRangDmgMultiplier;
        playerToReward->setRangedDamage(rangedDamageIncrease);
        
        cout << "Ranged Damage: " << rangedDamageIncrease << endl;
        
        int healAmount = playerToReward->getHealAmount();
        int healAmountIncrease = healAmount * c_incrHealMultiplier;
        playerToReward->setHealAmount(healAmountIncrease);
        
    }
    
    
    
};



class Level
{
    int id;
    string name;
    vector<Enemy*>enemies;
    int currentEnemyIndex;
    
    
    
    
public:
    
    //Constructors
    //Default Constructor
    Level() : id(c_ceroInt), name("Unamed Level"), currentEnemyIndex(0) {}
    
    //Parametrized Constructor
    Level(int levelID, string levelName)
        : id(levelID), name(levelName),
        currentEnemyIndex(0)
          
    {}
    
    //Destructor
    ~Level()
    {
        for (int i = 0; i < enemies.size(); i++)
        {
            delete enemies[i];
        }
        enemies.clear();
    }
    

    //Get Enemies
    
    Enemy* getEnemy()
    {
        if (currentEnemyIndex < enemies.size())
        {
            return enemies[currentEnemyIndex];
        }
        
        return nullptr;
    }
    
    //Check if all enemies are dead
    
    bool areAllEnemiesDead()
    {
        for (int i = 0; i < enemies.size(); i++)
        {
            if (enemies[i]->getHealth() > 0)
            {
                return false;
            }

        }
        
        return true;
    }
    
    //Get Level ID
    int getLevelID() {return id;}
    
    //Kill Current Enemy
    
    void killCurrentEnemy()
    {
        currentEnemyIndex++;
        
    }
    
    //Spawn Enemies
    
    void spawnEnemies(float c_enemyHealthInc, float c_enemyAttackInc)
    {
        for (int i = 0; i < id; i++)
        {
            Enemy *enemy = new Enemy(c_enemyHealth * c_enemyHealthInc, c_enemyAtkDamage * c_enemyAttackInc);
            enemies.push_back(enemy);
            
        }
        
        if(id == c_maxLevelCount)
        {
            MurlocBoss *murloc = new MurlocBoss(c_bossHealth, c_bossAtkDamage);
            enemies.push_back(murloc);
        }
    }
    
    //Add Rewrads Method
    
    void defineLevelReward(int LevelID, Player *player)
    {
        StatIncrease statIncrease;
        
        switch (LevelID)
        {
            case 1:
                
                player->addItem(InventoryItems::Map);
                statIncrease.increaseStats(player);
                break;
                
            case 2:
                player->addItem(InventoryItems::Sword);
                player->acqCrit(true);
                statIncrease.increaseStats(player);
                break;
                
            case 3:
                player->addItem(InventoryItems::Shield);
                player->acqBlock(true);
                statIncrease.increaseStats(player);
                break;
                
            case 4:
                player->addItem(InventoryItems::Armour);
                player->acqLifeSteal(true);
                statIncrease.increaseStats(player);
                break;
                
            case 5:
                player->addItem(InventoryItems::Bow);
                player->acqRangedAttack(true);
                statIncrease.increaseStats(player);
                break;
                
            default:
                break;
        }
        
        
    }
    
    const string& getLevelName() const
    {
        return name;
    }
    
    

};

class BattleManager
{
private:
    
    Level *level;
    
    bool isGameStarted = false;
    bool isBattleOngoing = false;
    bool isPlayerTurn = false;
    
public:
    
    //Getters
    
    bool gameStarted() {return isGameStarted;}
    bool playerTurn() {return isPlayerTurn;}
    bool battleOngoing() {return isBattleOngoing;}
    int levelID() {return level->getLevelID();}
    
    //Setters
    
    void setGameStarted(bool gameState) {isGameStarted = gameState;}
    void setPlayerTurn(bool playerTurn) {isPlayerTurn = playerTurn;}
    void setBattleOngoing(bool battleOngoing) {isBattleOngoing = battleOngoing;}
    
    
    
    
};

class Utility
{
public:
    static void clearConsole()
    {
        system("clear"); //MacOS
        //system("cls"); //Windows OS
    }
    static void waitForEnter()
    {
        cout << "(Press Enter to continue)" << endl;
        cin.get();
    }
    static void clearInputBuffer();
};

class Game
{
    
private:
    
public:
    
    
    Game()
    {
        player = nullptr;
    }
    
    ~Game() {}
    
    //Increase current level index

    bool clearLevel()
    {
        currentLevelIndex++;
        if (currentLevelIndex >= levels.size())
        {
            return false;
        }
        Level* currentLevel = levels[currentLevelIndex - 1];
        currentLevel->defineLevelReward(currentLevel->getLevelID(), player);

        return true;
    }
    
    void Init()
    {
        if (player == nullptr)
        {
            player = new Player();
        }
        
        currentLevelIndex = 0;
    }
    void Done()
    {
        if (player != nullptr)
        {
            delete player;
            player = nullptr;
        }
        
        for (int i = 0; i < levels.size(); i++)
        {
            delete levels[i];
        }
        
        levels.clear();
        
    }
    
    Level* GetCurrentLevel ()
    {
        if (currentLevelIndex >= c_maxLevelCount)
        {
            cout << "Error: Level does not exist!" << endl;
            return nullptr;
        }
        return levels[currentLevelIndex];
    }
    
    void Run()
    {
        if(isAppRunning)
        {
            return;
        }
        
        isAppRunning = true;
        
        string levelName;
        float eHealthIncFactor = 1.0f;
        float eAttackIncFactor = 1.0f;
        
        for (int i = c_ceroInt; i < c_maxLevelCount; i++)
        {
            levelName = format("Level {}", i + c_oneInt);
            
            Level* level = new Level(i + c_oneInt, levelName);
            level->spawnEnemies(eHealthIncFactor, eAttackIncFactor);
            levels.push_back(level);
            eHealthIncFactor *= c_eHealthIncFactor;
            eAttackIncFactor *= c_eAttackIncFactor;
        }
        
        
        char userInput;
        Level* currentLevel = levels[currentLevelIndex];
        Enemy* currentEnemy = currentLevel->getEnemy();
        
        while (isAppRunning)
        {
            if(!battleManager.gameStarted())
            {
                
                cout << "Hello! Welcome!" << endl;
                cout << "Your sister has been captured and taken from the village by Murlocs!" << endl;
                cout << "What do you want to do?" << endl;
                cout << "Save her (Press 'N' to start a new game)" << endl;
                cout << "Let them have her (Press 'Q' to quit the game" << endl;
                cout << "-----------------------" << endl;
                
                cin >> userInput;
                
                
                
                switch (userInput)
                {
                    case 'N':
                    case 'n':
                        //Start a new game
                        battleManager.setGameStarted(true);
                        battleManager.setBattleOngoing(true);
                        battleManager.setPlayerTurn(true);
                        currentLevelIndex = 0;
                        break;
                        
                    case 'Q':
                    case 'q':
                        //Quit the game
                        isAppRunning = false;
                        break;
                        
                    default:
                        //Incorrect input
                        break;
                }
            }
            
            else
            {
                printCurrentLevel();
                player->printStats();
                cout << "You encounter an enemy!" << endl;
                
                while(battleManager.battleOngoing())
                {
                    if(battleManager.playerTurn())
                    {
                        cout << "It's your Turn!" << endl;
                        cout << "Battle:" << endl;
                        cout << "Attack (Press 'A')" << endl;
                        if (player->getHasRangedAttck())
                        {
                            cout << "Ranged Attack (Press 'R')" << endl;
                        }
                        cout << "Heal (Press 'H')" << endl;
                        cout << "-----------------------" << endl;
                        
                        cin >> userInput;
                        
                        switch (userInput)
                        {
                            case 'A':
                            case 'a':
                                
                                player->meleeAttack(currentEnemy);
                                if (currentEnemy->getHealth() <= 0)
                                {
                                    cout << "Enemy Defeated!" << endl;
                                    currentLevel->killCurrentEnemy();
                                    currentEnemy = currentLevel->getEnemy();
                                    if (currentEnemy == nullptr)
                                    {
                                        if (clearLevel())
                                        {
                                           cout << currentLevel->getLevelName() << " Cleared!" << endl;
                                            cout << "-----------------------" << endl;
                                           printCurrentLevel();
                                           player->printStats();
                                           currentLevel = levels[currentLevelIndex];
                                           currentEnemy = currentLevel->getEnemy();
                                        }
                                        
                                        else
                                        {
                                            cout << "Congratulations! You saved your sister!" << endl;
                                            battleManager.setBattleOngoing(false);
                                            isAppRunning = false;
                                        }
                                    }
                                    
                                    break;
                                }
                                
                                battleManager.setPlayerTurn(false);
                                break;
                                
                            case 'R':
                            case 'r':
                                
                                if (player->getHasRangedAttck())
                                {
                                    player->rangedAttack(currentEnemy);
                                    
                                    battleManager.setPlayerTurn(false);
                                }
                                
                                
                                break;
                                
                            case 'H':
                            case 'h':
                                
                                player->heal(player->getHealAmount());
                                
                                battleManager.setPlayerTurn(false);
                                break;
                                
                            default:
                                //incorrect input
                                break;
                        }
                    }
                    
                    else
                    {
                        //enemy AI battle
                        
                        cout << "Enemy's turn!" << endl;
                        
                        int enemyDamage = currentEnemy->attack();
                           player->takeDamage(enemyDamage);
                           
                           if (player->getHealth() <= 0)
                           {
                               cout << "Game Over" << endl;
                               battleManager.setGameStarted(false);
                               battleManager.setBattleOngoing(false);
                           }
                        
                        battleManager.setPlayerTurn(true);
                    }
                }

                    
                
                if (player->getHealth() == 0)
                {
                    cout << "Game Over" << endl;
                    battleManager.setGameStarted(false);
                }
                
                
                
                
            }
            
        }
    }
    inline bool IsRunning() {return isAppRunning;}
    
protected:
    
    bool isAppRunning;
    Player* player;
    Enemy* enemy;
    vector<Level*>levels;
    int currentLevelIndex;
    BattleManager battleManager;
    
    void printCurrentLevel ()
    {
        cout << levels[currentLevelIndex]->getLevelName() << endl;
    }
    
    
    
};



int main()
{
    Game game;
    
    game.Init();
    game.Run();
    game.Done();

    return 0;
}
