/*
 * CareWidget class implementation file.
 * In Care mode, the Player can feed, groom, and give affection to their pet.
 * They can also view their pet's Condition, or wellness attributes.
 * Author(s): Sasha C. Guerrero
 * Created: 2/20/2026
 * Last Edited: 2/20/2026
 *
 * Current Edits author: Tanya Magurupira
 * Goal: Making sure progress bar gets updates on the care stats of the pet
 * date: 3/13/2026
 */
#include "CareWidget.h"
#include "GroomWidget.h"

CareWidget::CareWidget(Player *player, QWidget *parent)
    : QWidget{parent}, player(player)
{
    // Initialize grids, box, and layout
    layout = new QVBoxLayout();
    grid = new QGridLayout();
    careGrid = new QGridLayout();
    careBox = new QGroupBox();
    conditionBox = new QGroupBox();

    // Text labels
    hunger_label = new QLabel("Hunger");
    energy_label = new QLabel("Energy");
    strength_label = new QLabel("Strength");
    hygiene_label = new QLabel("Hygiene");
    intelligence_label = new QLabel("Intelligence");
    happiness_label = new QLabel("Happiness");
    age_days_label = new QLabel("Days Old");
    age_group_label = new QLabel("Age Group");
    age_days = new QLabel("0");
    age_group = new QLabel("Baby");

    // Progress bars (0-100 range)
    hunger_bar = new QProgressBar();
    energy_bar = new QProgressBar();
    strength_bar = new QProgressBar();
    hygiene_bar = new QProgressBar();
    intelligence_bar = new QProgressBar();
    happiness_bar = new QProgressBar();


    for (QProgressBar *bar : {hunger_bar, energy_bar, strength_bar,
                              hygiene_bar, intelligence_bar, happiness_bar}) {
        bar->setRange(0, 100);
        bar->setTextVisible(true);
    }

    // Buttons for care actions
    feed = new QPushButton("Feed");
    groom = new QPushButton("Groom");
    sleep = new QPushButton("Send to Sleep");
    affection = new QPushButton("Give Affection");

    // Add grids to layout
    conditionBox->setLayout(grid);
    careBox->setLayout(careGrid);
    layout->addWidget(conditionBox);
    layout->addWidget(careBox);
    this->setLayout(layout);

    // Add children to grid
    grid->addWidget(hunger_label, 0, 0, Qt::AlignLeft);
    grid->addWidget(energy_label, 1, 0, Qt::AlignLeft);
    grid->addWidget(strength_label, 2, 0, Qt::AlignLeft);
    grid->addWidget(hygiene_label, 3, 0, Qt::AlignLeft);
    grid->addWidget(intelligence_label, 4, 0, Qt::AlignLeft);
    grid->addWidget(happiness_label, 5, 0, Qt::AlignLeft);
    grid->addWidget(age_days_label, 6, 0, Qt::AlignLeft);
    grid->addWidget(age_group_label, 7, 0, Qt::AlignLeft);
    grid->addWidget(hunger_bar, 0, 1, Qt::AlignLeft);
    grid->addWidget(energy_bar, 1, 1, Qt::AlignLeft);
    grid->addWidget(strength_bar, 2, 1, Qt::AlignLeft);
    grid->addWidget(hygiene_bar, 3, 1, Qt::AlignLeft);
    grid->addWidget(intelligence_bar, 4, 1, Qt::AlignLeft);
    grid->addWidget(happiness_bar, 5, 1, Qt::AlignLeft);
    grid->addWidget(age_days, 6, 1, Qt::AlignLeft);
    grid->addWidget(age_group, 7, 1, Qt::AlignLeft);
    conditionBox->setTitle("Condition");

    // Add children to careGrid
    careGrid->addWidget(feed, 0, 0, Qt::AlignCenter);
    careGrid->addWidget(groom, 1, 0, Qt::AlignCenter);
    careGrid->addWidget(sleep, 0, 1, Qt::AlignCenter);
    careGrid->addWidget(affection, 1, 1, Qt::AlignCenter);
    careBox->setTitle("Care Actions");

    // Assemble layout
    conditionBox->setLayout(grid);
    careBox->setLayout(careGrid);
    layout->addWidget(conditionBox);
    layout->addWidget(careBox);
    this->setLayout(layout);

    // Connect buttons to slots
    connect(feed,      SIGNAL(clicked()), this, SLOT(feedPet()));
    connect(groom,     SIGNAL(clicked()), this, SLOT(groomPet()));
    connect(sleep,     SIGNAL(clicked()), this, SLOT(sendPetToSleep()));
    connect(affection, SIGNAL(clicked()), this, SLOT(givePetAffection()));

    // Load initial values
    updateStats();

}


void CareWidget::updateStats()
{
    //updateStats of the pet condition
    piPet pet = player->getPet();

    hunger_bar->setValue(pet.getHunger());
    energy_bar->setValue(pet.getEnergy());
    strength_bar->setValue(pet.getStrength());
    hygiene_bar->setValue(pet.getHygiene());
    intelligence_bar->setValue(pet.getIntelligence());
    happiness_bar->setValue(pet.getHappiness());

    age_days->setText(QString::number(pet.getAgeDays()));

    //Map ageGroup int to a readable string
    QStringList groups = {"Child", "Teen", "Adult"};
    int g = pet.getAgeGroup();
    age_group->setText((g >= 0 && g < groups.size()) ? groups[g] : "Unknown");

}

void CareWidget::feedPet()
{
    // increase hunger
    piPet pet = player->getPet();
    if (pet.getHunger() >= 100) return; // already full
    player->feedPet();
    updateStats();
}

void CareWidget::groomPet()
{
    emit hygieneRequested();

    // increase hygiene
    piPet pet = player->getPet();
    if (pet.getHygiene() >= 100) return; // already clean
    player->groomPet(); // player grooms the pet
    updateStats();
}

void CareWidget::sendPetToSleep()
{
    // increase energy
    piPet pet = player->getPet();
    if (pet.getEnergy() >= 100) return; // already rested
    player->sendPetToSleep();
    updateStats();
}

void CareWidget::givePetAffection()
{
    emit affectionRequested();

    // increase affection
    piPet pet = player->getPet();
    if (pet.getHappiness() >= 100) return; //already max happiness
    player->givePetAffection(); // player gives affection
    updateStats();
}

