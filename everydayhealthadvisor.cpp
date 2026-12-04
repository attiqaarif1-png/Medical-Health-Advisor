#include <iostream>
#include <string>
using namespace std;

#define TABLE_SIZE 30
#define DISEASES 8
#define SYMPTOMS 5

// ---------------- Hash Node ----------------
struct HashNode {
    string symptom;
    int weight;
    HashNode* next;
};

// ---------------- Hash Table ----------------
HashNode* hashTable[TABLE_SIZE];

// ---------------- Hash Function ----------------
int hashFunction(string key) {
    int sum = 0;
    for (int i = 0; i < key.length(); i++)
        sum += key[i];
    return sum % TABLE_SIZE;
}

// ---------------- Clear Hash Table ----------------
void clearTable() {
    for (int i = 0; i < TABLE_SIZE; i++)
        hashTable[i] = NULL;
}

// ---------------- Insert Symptom ----------------
void insertSymptom(string symptom, int weight) {
    int index = hashFunction(symptom);
    HashNode* newNode = new HashNode;
    newNode->symptom = symptom;
    newNode->weight = weight;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

// ---------------- Search Symptom ----------------
int searchSymptom(string symptom) {
    int index = hashFunction(symptom);
    HashNode* temp = hashTable[index];
    while (temp != NULL) {
        if (temp->symptom == symptom)
            return temp->weight;
        temp = temp->next;
    }
    return 0;
}

int main() {

    // ---------------- Project Name ----------------
    cout << "=========================================\n";
    cout << "        EveryDay Health Advisor\n";
    cout << "=========================================\n\n";

    // ---------------- Disease Data ----------------
    string diseaseNames[DISEASES] = {
        "Dengue Fever",
        "Migraine",
        "Food Poisoning",
        "Seasonal Allergy",
        "Bronchitis",
        "Anemia",
        "Typhoid Fever",
        "Urinary Tract Infection"
    };

    int cases2024[DISEASES] = {3587, 587, 1649, 245047, 9789, 25076, 6980, 579};
    int cases2025[DISEASES] = {1858, 482, 1204, 21266, 8069, 111709, 4517, 320};

    string diseaseSymptoms[DISEASES][SYMPTOMS] = {
        {"high fever", "joint pain", "rash", "fatigue", ""},
        {"headache", "light sensitivity", "nausea", "", ""},
        {"vomiting", "diarrhea", "stomach pain", "nausea", ""},
        {"sneezing", "itchy eyes", "runny nose", "", ""},
        {"persistent cough", "chest tightness", "wheezing", "", ""},
        {"fatigue", "dizziness", "pale skin", "", ""},
        {"prolonged fever", "abdominal pain", "loss of appetite", "", ""},
        {"burning urination", "frequent urination", "lower abdominal pain", "", ""}
    };

    int symptomWeights[DISEASES][SYMPTOMS] = {
        {3, 3, 2, 1, 0},
        {3, 2, 2, 0, 0},
        {3, 3, 2, 2, 0},
        {2, 2, 2, 0, 0},
        {3, 2, 2, 0, 0},
        {2, 2, 2, 0, 0},
        {3, 2, 2, 0, 0},
        {3, 2, 2, 0, 0}
    };

    string precautions[DISEASES][3] = {
        {"Rest", "Drink fluids", "Avoid mosquito bites"},
        {"Rest in dark room", "Reduce stress", "Stay hydrated"},
        {"Eat light food", "Stay hydrated", "Avoid contaminated food"},
        {"Avoid allergens", "Wear mask", "Stay indoors if pollen high"},
        {"Avoid smoking", "Use humidifier", "Consult doctor"},
        {"Iron-rich diet", "Rest", "Avoid overexertion"},
        {"Drink fluids", "Avoid street food", "Consult doctor"},
        {"Drink water", "Maintain hygiene", "Avoid holding urine"}
    };

    string medications[DISEASES][3] = {
        {"Paracetamol", "Pain reliever", "Vitamin C"},
        {"Pain relievers", "Anti-nausea", "Migraine medication"},
        {"Oral rehydration salts", "Antiemetic", "Antibiotics if needed"},
        {"Antihistamines", "Nasal spray", "Eye drops"},
        {"Cough syrup", "Bronchodilator", "Antibiotics if needed"},
        {"Iron supplements", "Vitamin B12", "Multivitamins"},
        {"Antibiotics", "Paracetamol", "Probiotics"},
        {"Antibiotics", "Pain reliever", "Cranberry tablets"}
    };

    string userSymptoms[2] = {"", ""};
    int choice;
    int bestDisease = -1;
    int bestScore = 0;

    do {
        cout << "\n================ Menu ================\n";
        cout << "1. Disease and Symptoms\n";
        cout << "2. Predict Disease\n";
        cout << "3. Medication and Precautions\n";
        cout << "4. Prediction in 2026\n";
        cout << "5. Receipt\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "\nAvailable Diseases and Symptoms:\n";
                for (int d = 0; d < DISEASES; d++) {
                    cout << d+1 << ". " << diseaseNames[d] << " - ";
                    for (int s = 0; s < SYMPTOMS; s++) {
                        if (diseaseSymptoms[d][s] != "")
                            cout << diseaseSymptoms[d][s] << ", ";
                    }
                    cout << endl;
                }

                cout << "\nEnter 2 symptoms you have:\n";
                for (int i = 0; i < 2; i++) {
                    cout << "Symptom " << i + 1 << ": ";
                    getline(cin, userSymptoms[i]);
                }
                break;

            case 2:
                bestScore = 0;
                bestDisease = -1;
                for (int d = 0; d < DISEASES; d++) {
                    clearTable();
                    int score = 0;
                    for (int s = 0; s < SYMPTOMS; s++) {
                        if (diseaseSymptoms[d][s] != "")
                            insertSymptom(diseaseSymptoms[d][s], symptomWeights[d][s]);
                    }
                    for (int u = 0; u < 2; u++) {
                        if(userSymptoms[u] != "")
                            score += searchSymptom(userSymptoms[u]);
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        bestDisease = d;
                    }
                }
                if (bestDisease != -1 && bestScore > 0) {
                    cout << "\nPredicted Disease: " << diseaseNames[bestDisease] << endl;
                } else {
                    cout << "\nDisease could not be clearly identified.\n";
                }
                break;

            case 3:
                if (bestDisease != -1) {
                    cout << "\nPrecautions:\n";
                    for (int i = 0; i < 3; i++)
                        cout << "- " << precautions[bestDisease][i] << endl;
                    cout << "\nMedications:\n";
                    for (int i = 0; i < 3; i++)
                        cout << "- " << medications[bestDisease][i] << endl;
                } else {
                    cout << "No disease predicted yet.\n";
                }
                break;

            case 4:
                if (bestDisease != -1) {
                    cout << "\nPredicted Cases:\n";
                    cout << "Cases in 2024: " << cases2024[bestDisease] << endl;
                    cout << "Cases in 2025: " << cases2025[bestDisease] << endl;
                    int growth = cases2025[bestDisease] - cases2024[bestDisease];
                    int prediction2026 = cases2025[bestDisease] + growth;
                    cout << "Predicted Cases in 2026: " << prediction2026 << endl;
                } else {
                    cout << "No disease predicted yet.\n";
                }
                break;

            case 5:
                cout << "\n============= Health Receipt =============\n";
                if (bestDisease != -1) {
                    int growth = cases2025[bestDisease] - cases2024[bestDisease];
                    int prediction2026 = cases2025[bestDisease] + growth;

                    cout << "Predicted Disease: " << diseaseNames[bestDisease] << endl;
                    cout << "Cases in 2024: " << cases2024[bestDisease] << endl;
                    cout << "Cases in 2025: " << cases2025[bestDisease] << endl;
                    cout << "Predicted Cases in 2026: " << prediction2026 << endl;

                    cout << "\nPrecautions:\n";
                    for (int i = 0; i < 3; i++)
                        cout << "- " << precautions[bestDisease][i] << endl;

                    cout << "\nMedications:\n";
                    for (int i = 0; i < 3; i++)
                        cout << "- " << medications[bestDisease][i] << endl;
                } else {
                    cout << "No disease predicted yet.\n";
                }
                cout << "==========================================\n";
                break;

            case 6:
                cout << "Thank You for Visiting EveryDay Health Advisor\n\n";
                cout << "Agar Ap ko in mey se koi bemari nahi h toh humare pas Weham ka koi illaj nahi hai! Shukeriya!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
