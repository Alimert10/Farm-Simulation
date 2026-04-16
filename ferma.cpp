#include "ferma.h"
#include <iostream>
#include <cstring>
#include <fstream>

int IOManager::readWord(std::ifstream& fin, char* buf, int maxlen) const // citire cuvant 
{
    char ch; // caracter curent
    int started = 0; // marcare daca am inceput cuvantul
    int cnt = 0; // nr caractere copiate

    while (fin.get(ch)) // citire caracter cu caracter
    {
        int isSpace = 0; // verificare spatiu sau nu
        if (ch == ' ' || ch == '\t' || ch == '\n' ||
            ch == '\r' || ch == '\f' || ch == '\v')
        {
            isSpace = 1;
        }

        if (isSpace == 1)
        {
            if (started == 1)
            {
                buf[cnt] = '\0';
                return 1;
            }
        }
        else
        {
            started = 1;
            if (cnt < maxlen - 1)
            {
                buf[cnt] = ch;
                cnt = cnt + 1;
            }
        }
    }

    if (cnt > 0)
    {
        buf[cnt] = '\0';
        return 1;
    }

    return 0;
}


Crop::Crop() : m_name{0}, m_grow(0), m_cost(0), m_price(0)
{
}

void Crop::init(const char* name, int grow, int cost, int price) // initializare valori
{
    std::strncpy(m_name, name, MAX_NAME - 1);
    m_name[MAX_NAME - 1] = '\0';
    m_grow = grow;
    m_cost = cost;
    m_price = price;
}

const char* Crop::getName() const 
{ return m_name; 
}
int Crop::getGrow() const 
{ return m_grow; 
}
int Crop::getCost() const 
{ return m_cost; 
}
int Crop::getPrice() const 
{ return m_price; 
}

float Crop::profitPerDay() const
{
    if (m_grow <= 0)
    {
        return -1;
    }
    return ((m_price - m_cost) * 1.0) / (m_grow * 1.0);  // profit pe zi
}

int Crop::netProfit() const // profit net (pret - cost)
{
    return m_price - m_cost;
}

Plot::Plot()
    : m_hasCrop(0), m_cropId(-1), m_plantDay(-1),
      m_lastCropId(-1), m_lastHarvestDay(-1), m_r(0), m_c(0)
{
}

void Plot::setCoord(int r, int c) // setare coordonate de afisare
{
    m_r = r;
    m_c = c;
}

int Plot::row() const // linia patratului
{ return m_r; 
} 
int Plot::col() const // coloana patratului
{ return m_c; 
}
int Plot::hasCrop() const // patrat ocupat/liber
{ return m_hasCrop; 
} 
int Plot::cropId() const // id leguma plantata
{ return m_cropId; 
}
int Plot::plantDay() const // ziua plantarii culturii curente
{ return m_plantDay; 
}
int Plot::lastCropId() const // id ultima leguma plantata
{ return m_lastCropId; 
}
int Plot::lastHarvestDay() const // ultima leguma culeasa
{ return m_lastHarvestDay;
}

void Plot::plant(int cropId, int day) // marcheaza plantarea
{
    m_hasCrop = 1;
    m_cropId = cropId;
    m_plantDay = day;
}

int Plot::harvest(int day) // culegere
{
    if (m_hasCrop == 0)
    {
        return -1;
    }

    int oldId = m_cropId;
    m_hasCrop = 0;
    m_cropId = -1;
    m_plantDay = -1;
    m_lastCropId = oldId;
    m_lastHarvestDay = day;

    return oldId; // id leguma culeasa
}

int Plot::isMature(int day, int grow) const // verificare daca a trecut suficient timp de la plantare
{
    if (m_hasCrop == 0 || m_cropId < 0)
    {
        return 0;
    }
    return (day - m_plantDay) >= grow;
}

Rotation::Rotation()
    : m_allowedprevious{{0}}, m_hasNA{0}, m_n(0)
{
}

void Rotation::init(int n)
{
    m_n = n;
    int i = 0;
    while (i < m_n)
    {
        m_hasNA[i] = 0;
        int j = 0;
        while (j < m_n)
        {
            m_allowedprevious[i][j] = 0;
            j = j + 1;
        }
        i = i + 1;
    }
}

void Rotation::setN(int n)
{
    m_n = n;
}

void Rotation::setNA(int i) // setare cultura 
{
    if (i >= 0 && i < m_n)
    {
        m_hasNA[i] = 1;
    }
}

void Rotation::addRule(int current, int previous) // regula (leguma curenta se poate planta dupa leguma precedenta)
{
    if (current >= 0 && current < m_n && previous >= 0 && previous < m_n)
    {
        m_allowedprevious[current][previous] = 1;
    }
}

int Rotation::canPlantAfter(int current, int previous) const // regula plantare
{
    if (current < 0 || current >= m_n)
    {
        return 0;
    }

    if (previous < 0)
    {
        if (m_hasNA[current] == 1) // verificare daca planta curenta poate fi plantata dupa orice ("N/A")
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

    if (m_hasNA[current] == 1) 
    {
        return 1;
    }

    return m_allowedprevious[current][previous];
}

int Rotation::isPlantingAllowed(const Plot& p, int currentCropId, int day) const // verificare daca se poate planta
{
    if (p.hasCrop() == 1) // nu se poate planta peste leguma deja plantata
    {
        return 0;
    }

    if (currentCropId < 0 || currentCropId >= m_n)
    {
        return 0;
    }

    if (p.lastHarvestDay() >= 0)
    {
        if (day - p.lastHarvestDay() < 1) // trecere minim o zi de la plantare
        {
            return 0;
        }
    }

    if (canPlantAfter(currentCropId, p.lastCropId()) == 0)
    {
        return 0;
    }

    if (p.lastCropId() == currentCropId && p.lastHarvestDay() >= 0) // plantare leguma peste acelasi tip de leguma
    {
        if (day - p.lastHarvestDay() < SAME_CROP_PAUSE)
        {
            return 0;
        }
    }

    return 1;
}

Farm::Farm()
    : m_L(0), m_ZILE(0), m_money(0), m_N(0), m_crops(), m_plots()
{
}

void Farm::setL(int L) { m_L = L; }
void Farm::setZile(int zile) { m_ZILE = zile; }
void Farm::setMoney(int money) { m_money = money; }
void Farm::setN(int n) { m_N = n; }

void Farm::setCrop(int i, const Crop& c) // setare tip de leguma 
{
    if (i >= 0 && i < m_N)
    {
        m_crops[i] = c;
    }
}

void Farm::initPlots() // creare si localizare patrate (k = r * L + c)
                       // r = linie, L = dimensiune, c = coloana
{
    int r = 0;
    while (r < m_L)
    {
        int c = 0;
        while (c < m_L)
        {
            int k = r * m_L + c;
            m_plots[k] = Plot();
            m_plots[k].setCoord(r, c);
            c = c + 1;
        }
        r = r + 1;
    }
}

int Farm::getL() const 
{ return m_L; 
}
int Farm::getZile() const 
{ return m_ZILE; 
}
int Farm::getMoney() const 
{ return m_money; 
}
int Farm::getN() const 
{ return m_N; 
}

void Farm::addMoney(int bani) // adaugare bani din cules
{
    m_money += bani;
}

int Farm::spendMoney(int cost) // cheltuire bani pentru plantare
{
    if (cost > m_money)
    {
        return 0;
    }
    m_money -= cost;
    return 1;
}

Crop* Farm::getCrops() 
{ return m_crops;
}
const Crop* Farm::getCrops() const 
{ return m_crops; 
}

Plot* Farm::plotAt(int r, int c)
{
    return &m_plots[r * m_L + c];
}

const Plot* Farm::plotAt(int r, int c) const
{
    return &m_plots[r * m_L + c];
}

IOManager::IOManager() : m_out()
{
}

int IOManager::readInput(Farm& farm, Rotation& rotation, const char* path) const
{
    std::ifstream fin(path);
    if (!fin.is_open())
    {
        return 0;
    }

    // format L L zile bani N

    int Lr = 0, Lc = 0, ZILE = 0, MONEY = 0, N = 0;
    fin >> Lr >> Lc >> ZILE >> MONEY >> N;

    if (Lr < 1 || Lr > MAX_L) return 0;
    if (Lc < 1 || Lc > MAX_L) return 0;
    if (Lr != Lc) return 0;
    if (ZILE < 1 || ZILE > MAX_ZILE) return 0;
    if (MONEY < 1 || MONEY > MAX_BANI) return 0;
    if (N < 1 || N > MAX_N) return 0;

    farm.setL(Lr);
    farm.setZile(ZILE);
    farm.setMoney(MONEY);
    farm.setN(N);

    int i = 0;
    while (i < N) // citire leguma, nr de zile pana la maturizare, cost, pretul primit la culegere
    {
        char nm[MAX_NAME];
        int g = 0, cost = 0, price = 0;

        if (readWord(fin, nm, MAX_NAME) == 0) 
            return 0;
        fin >> g >> cost >> price;

        Crop c;
        c.init(nm, g, cost, price);
        farm.setCrop(i, c);

        i = i + 1;
    }

    char key[32];
    int M = 0;
    if (readWord(fin, key, 32) == 0) 
        return 0;
    fin >> M;
    if (std::strcmp(key, "ROTATIE") != 0) 
        return 0;

    rotation.init(N);
    rotation.setN(N);

    i = 0;
    while (i < M) // citire leguma anterioara si curenta
    {
        char currentName[MAX_NAME];
        char previousName[MAX_NAME];

        if (readWord(fin, currentName, MAX_NAME) == 0) 
            return 0;
        if (readWord(fin, previousName, MAX_NAME) == 0) 
            return 0;

        int currentId = -1;
        int k1 = 0;
        while (k1 < N)
        {
            if (std::strcmp(farm.getCrops()[k1].getName(), currentName) == 0)
            {
                currentId = k1;
            }
            k1 = k1 + 1;
        }

        if (currentId >= 0)
        {
            if (std::strcmp(previousName, "N/A") == 0) // marcare legume curenta N/A
            {
                rotation.setNA(currentId);
            }
            else // cauta leguma anterioara
            {
                int previousId = -1;
                int k2 = 0;
                while (k2 < N)
                {
                    if (std::strcmp(farm.getCrops()[k2].getName(), previousName) == 0)
                    {
                        previousId = k2;
                    }
                    k2 = k2 + 1;
                }
                if (previousId >= 0)
                {
                    rotation.addRule(currentId, previousId);
                }
            }
        }

        i = i + 1;
    }

    farm.initPlots();
    return 1;
}

int IOManager::openOutput(const char* path) // deschidere fisier output
{
    m_out.open(path);
    if (!m_out.is_open())
    {
        return 0;
    }
    return 1;
}

void IOManager::writeCoord(int r, int c) // scriere coordonate in fisier de tipul 00x00 etc
{
    char r0 = (char)('0' + ((r / 10) % 10));
    char r1 = (char)('0' + (r % 10));
    char c0 = (char)('0' + ((c / 10) % 10));
    char c1 = (char)('0' + (c % 10));

    m_out.put(r0);
    m_out.put(r1);
    m_out.put('x');
    m_out.put(c0);
    m_out.put(c1);
}

void IOManager::writePlant(int day, int r, int c, const char* cropName) // scriere plantare
{
    if (m_out.is_open())
    {
        m_out << day << " planteaza ";
        writeCoord(r, c);
        m_out << " " << cropName << "\n";
    }
}

void IOManager::writeHarvest(int day, int r, int c) // scriere culegere
{
    if (m_out.is_open())
    {
        m_out << day << " culege ";
        writeCoord(r, c);
        m_out << "\n";
    }
}

void IOManager::writeFinalMoney(int money) // scriere suma finala
{
    if (m_out.is_open())
    {
        m_out << "SUMA_FINALA: " << money << "\n";
    }
}

void IOManager::closeOutput() // inchidere fisier output
{
    if (m_out.is_open())
    {
        m_out.close();
    }
}

Strategy::Strategy()
{
}

float Strategy::successorProfitPerDay(const Farm& farm,
                                      const Rotation& rotation,
                                      int cropId_i,
                                      int day) const
{
    const Crop* crops = farm.getCrops();
    int n = farm.getN();
    int zile = farm.getZile();

    const Crop& ci = crops[cropId_i];
    int grow_i = ci.getGrow();
    int net_i = ci.netProfit();

    if (day + grow_i > zile) // daca nu se maturizeaza leguma pana la final nu o luam in considerare
    {
        return -1.0; 
    }

    int harvest_day = day + grow_i; // ziua culegerii

    float bestSuccScore = -99999999.0;
    int bestSuccNet = 0;
    int bestSuccGrow = 0;
    int bestPause = 0;

    for (int j = 0; j < n; j++) 
    {
        if (rotation.canPlantAfter(j, cropId_i) == 0) // parcurgere fiecare leguma si sare peste cele ce nu respecta rotatia
        {
            continue;
        }

        // ziua la care poate fi plantata urmatoarea leguma
        int succPlantDay = harvest_day + 1; 
        int pause = 1;

        if (j == cropId_i)
        {
            succPlantDay = harvest_day + SAME_CROP_PAUSE;
            pause = SAME_CROP_PAUSE;
        }
        if (succPlantDay + crops[j].getGrow() > zile) // nu consideram daca urmatoarea leguma nu e matura
        {
            continue;
        }

        int succNet = crops[j].netProfit();
        int succGrow = crops[j].getGrow();
        float succScore = (float)succNet / (float)succGrow; 
        // alegere urmatoarea leguma dupa profit/zi
        if (succScore > bestSuccScore)
        {
            bestSuccScore = succScore;
            bestSuccNet = succNet;
            bestSuccGrow = succGrow;
            bestPause = pause;
        }
        else if (succScore == bestSuccScore)
        {
            if (succNet > bestSuccNet)
            {
                bestSuccScore = succScore;
                bestSuccNet = succNet;
                bestSuccGrow = succGrow;
                bestPause = pause;
            }
            else if (succNet == bestSuccNet)
            {
                if (succGrow < bestSuccGrow || bestSuccGrow == 0)
                {
                    bestSuccScore = succScore;
                    bestSuccNet = succNet;
                    bestSuccGrow = succGrow;
                    bestPause = pause;
                }
            }
        }
    }

    
    if (bestSuccScore < -10000000)
    {
        float totalNet = (float)net_i;
        float totalDays = (float)(zile - day + 1);
        if (totalDays <= 0) 
            return 0.0;
        return totalNet / totalDays;
    }

    float totalNet = (float)net_i + (float)bestSuccNet;
    float totalDays = (float)grow_i + (float)bestPause + (float)bestSuccGrow;
    
    if (totalDays <= 0) 
    {
         return (float)net_i / (float)(zile - day + 1);
    }
    
    return totalNet / totalDays;
}

int Strategy::chooseBestCrop(const Farm& farm,
                             const Rotation& rotation,
                             const Plot& p,
                             int day,
                             int money) const // decidere ce leguma trebuie sa fie plantata
{
    const Crop* crops = farm.getCrops();
    int n = farm.getN();

    int best = -1;
    float bestScore = -10000;
    int bestNet = -10000;
    int bestGrow = 10000;

    int i = 0;
    while (i < n)
    {
        const Crop& ci = crops[i];

        int canAfford   = (ci.getCost() <= money);
        int growsInTime = (day + ci.getGrow() <= farm.getZile());
        int allowedNow  = rotation.isPlantingAllowed(p, i, day);

        if (canAfford == 1)
        {
            if (growsInTime == 1)
            {
                if (allowedNow == 1)
                {
                    // Folosim scorul cu lookahead asupra succesorului
                    float score = successorProfitPerDay(farm, rotation, i, day);
                    int nprofit = ci.netProfit();
                    int grow = ci.getGrow();

                    int better = 0;
                    if (score > bestScore)
                    {
                        better = 1;
                    }
                    else
                    {
                        if (score == bestScore)
                        {
                            if (nprofit > bestNet)
                            {
                                better = 1;
                            }
                            else
                            {
                                if (nprofit == bestNet)
                                {
                                    if (grow < bestGrow)
                                    {
                                        better = 1;
                                    }
                                }
                            }
                        }
                    }

                    if (better == 1)
                    {
                        best = i;
                        bestScore = score;
                        bestNet = nprofit;
                        bestGrow = grow;
                    }
                }
            }
        }

        i = i + 1;
    }

    return best;
}

int Strategy::run(Farm& farm,
                  const Rotation& rotation,
                  IOManager& io) const // aflare dimensiuni si nr zile
{
    int L = farm.getL();
    int zile = farm.getZile();

    int day = 1;
    while (day <= zile) // parcurgere patrate; dacă un patrat e ocupat si 
                        //leguma e matura, culege, adauga pretul la bani si scrie actiunea în fisier.
    {
        int r = 0;
        while (r < L)
        {
            int c = 0;
            while (c < L)
            {
                Plot* p = farm.plotAt(r, c);
                int has = p->hasCrop();

                if (has == 1)
                {
                    int grow = farm.getCrops()[p->cropId()].getGrow();
                    int mature = p->isMature(day, grow);

                    if (mature == 1)
                    {
                        int id = p->harvest(day);
                        if (id >= 0)
                        {
                            farm.addMoney(farm.getCrops()[id].getPrice());
                            io.writeHarvest(day, r, c);
                        }
                    }
                }

                c = c + 1;
            }
            r = r + 1;
        }

        r = 0;
        while (r < L) // reparcurgere unde daca mai ramane un patrat liber
                      // si mai sunt bani disponibili se planteaza cea mai bine aleasa leguma (chooseBestCrop)
        {
            int c = 0;
            while (c < L)
            {
                Plot* p = farm.plotAt(r, c);
                int free = (p->hasCrop() == 0);
                int hasMoney = (farm.getMoney() > 0);

                if (free == 1)
                {
                    if (hasMoney == 1)
                    {
                        int chosen = chooseBestCrop(farm, rotation, *p, day, farm.getMoney());
                        if (chosen >= 0)
                        {
                            const Crop& ct = farm.getCrops()[chosen];
                            int canPay = farm.spendMoney(ct.getCost());
                            if (canPay == 1)
                            {
                                p->plant(chosen, day);
                                io.writePlant(day, r, c, ct.getName());
                            }
                        }
                    }
                }

                c = c + 1;
            }
            r = r + 1;
        }

        day = day + 1;
    }

    return 0;
}

int runFerma(const char* inputPath, const char* outputPath) // rulare simulare ferma
{
    Farm farm;
    Rotation rotation;
    IOManager io;
    Strategy strategy;

    if (io.readInput(farm, rotation, inputPath) == 0)
    {
        std::cerr << "Eroare: nu se poate citi fisierul " << inputPath << "\n";
        return 1;
    }

    if (io.openOutput(outputPath) == 0)
    {
        std::cerr << "Eroare: nu se poate scrie fisierul " << outputPath << "\n";
        return 1;
    }

    strategy.run(farm, rotation, io);
    io.writeFinalMoney(farm.getMoney());
    io.closeOutput();

    return 0;
}
