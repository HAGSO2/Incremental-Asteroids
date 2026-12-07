#include "ProgramFlow/ISerializable.hpp"

#pragma once

using namespace std;

struct Upgrade
{
    int id;
    string name;
    string description;
    string iconPath;
    int cost;
    int level;
    int time;

    Upgrade(int id, std::string name, std::string description, std::string iconPath, int cost, int level, int time) : id(id), name(name), description(description), iconPath(iconPath), cost(cost), level(level), time(time) {};
    json ToJson() const
    {
        json upgradeJson;
        upgradeJson["id"] = id;
        upgradeJson["name"] = name;
        upgradeJson["description"] = description;
        upgradeJson["iconPath"] = iconPath;
        upgradeJson["cost"] = cost;
        upgradeJson["level"] = level;
        upgradeJson["time"] = time;
        return upgradeJson;
    }
};

class UpgradeManager : public ISerializable
{
    vector<Upgrade> upgrades;

public:
    UpgradeManager(std::string filename) : ISerializable(filename) {};
    virtual ~UpgradeManager() = default;
    void Save(json &out) const override;
    void Load(const json &in) override;
    void AddUpgrade(const Upgrade &upgrade)
    {
        upgrades.push_back(upgrade);
    }
    vector<Upgrade> GetUpgrades() const
    {
        return upgrades;
    }
};