#ifndef FERMA_H
#define FERMA_H

#define MAX_L 99
#define MAX_ZILE 1000
#define MAX_BANI 100000
#define MAX_N 20
#define MAX_NAME 32
#define MAX_PLOTS (MAX_L * MAX_L)
#define SAME_CROP_PAUSE 3

#include <fstream>

class Crop
{
private:
    char m_name[MAX_NAME];
    int m_grow;
    int m_cost;
    int m_price;

public:
    Crop();

    void init(const char *name, int grow, int cost, int price);

    const char *getName() const;
    int getGrow() const;
    int getCost() const;
    int getPrice() const;

    float profitPerDay() const;
    int netProfit() const;
};

class Plot
{
private:
    int m_hasCrop;  
    int m_cropId;   // id leguma curenta
    int m_plantDay; // ziua plantarii curente

    int m_lastCropId;     // id ultima leguma culeasa
    int m_lastHarvestDay; // ziua plantei culese precedent

    int m_r; // coordonate pentru output
    int m_c;

public:
    Plot();

    void setCoord(int r, int c);

    int row() const;
    int col() const;

    int hasCrop() const;
    int cropId() const;
    int plantDay() const;

    int lastCropId() const;
    int lastHarvestDay() const;

    void plant(int cropId, int day);
    int harvest(int day);
    int isMature(int day, int grow) const;
};

class Rotation
{
private:
    int m_allowedprevious[MAX_N][MAX_N];
    int m_hasNA[MAX_N];
    int m_n;

public:
    Rotation();

    void init(int n);
    void setN(int n);
    void setNA(int i);
    void addRule(int current, int previous);

    int canPlantAfter(int current, int previous) const;
    int isPlantingAllowed(const Plot &p, int currentCropId, int day) const;
};

class Farm
{
private:
    int m_L;
    int m_ZILE;
    int m_money;
    int m_N;

    Crop m_crops[MAX_N];     // vector de legume ( se stocheaza tipul de leguma)
    Plot m_plots[MAX_PLOTS]; // starea fiecarui patrat

public:
    Farm();

    void setL(int L);
    void setZile(int zile);
    void setMoney(int money);
    void setN(int n);

    void setCrop(int i, const Crop &c);
    void initPlots();

    int getL() const;
    int getZile() const;
    int getMoney() const;
    int getN() const;

    void addMoney(int bani);
    int spendMoney(int cost);

    Crop *getCrops();
    const Crop *getCrops() const;

    Plot *plotAt(int r, int c);
    const Plot *plotAt(int r, int c) const;
};

class IOManager
{
public:
    IOManager();
    int readWord(std::ifstream &fin, char *buf, int maxlen) const;
    int readInput(Farm &farm, Rotation &rotation, const char *path) const;

    int openOutput(const char *path);
    void writePlant(int day, int r, int c, const char *cropName);
    void writeHarvest(int day, int r, int c);
    void writeFinalMoney(int money);
    void closeOutput();
    void writeCoord(int r, int c);
    std::ofstream m_out;
};

class Strategy
{
public:
    Strategy();

    int run(Farm &farm, const Rotation &rotation, IOManager &io) const;

    int chooseBestCrop(const Farm &farm,
                       const Rotation &rotation,
                       const Plot &p,
                       int day,
                       int money) const;
    float successorProfitPerDay(const Farm &farm,
                                const Rotation &rotation,
                                int cropId_i,
                                int day) const;
};

int runFerma(const char *inputPath, const char *outputPath);

#endif 
