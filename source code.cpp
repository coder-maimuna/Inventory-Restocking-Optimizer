#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <fstream>

using namespace std;

// ======= STRUCTS =======
struct RawMaterial {
    string name;
    int quantity;
    double unitCost;
};

struct Product {
    string name;
    map<string, int> materialsUsed;
    double laborCost;
    double sellingPrice;
    double totalCost;
};

// ======= GLOBALS =======
map<string, RawMaterial> rawMaterials;
map<string, Product> products;

// ======= MERGE SORT (Divide & Conquer) =======
bool compareByQuantity(const RawMaterial& a, const RawMaterial& b) {
    return a.quantity < b.quantity;
}

void merge(vector<RawMaterial>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<RawMaterial> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int i = 0; i < n2; i++) R[i] = arr[m + 1 + i];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (compareByQuantity(L[i], R[j])) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<RawMaterial>& arr, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// ======= MONITOR RAW MATERIALS =======
void monitorRawMaterials() {
    vector<RawMaterial> materialList;
    for (auto& pair : rawMaterials)
        materialList.push_back(pair.second);

    if(!materialList.empty())
        mergeSort(materialList, 0, materialList.size() - 1);

    cout << "\n Sorted Raw Materials (by Quantity):\n";
    for (const auto& rm : materialList) {
        cout << " - " << rm.name << ": " << rm.quantity << " units (Unit Cost: $" << rm.unitCost << ")\n";
        if (rm.quantity < 100) {
            cout << "   ⚠ Warning: Low stock!\n";
        }
    }
    cout << endl;
}

// ======= ADD RAW MATERIAL =======
void addRawMaterial() {
    RawMaterial rm;
    cout << "Enter raw material name: ";
    cin >> rm.name;
    cout << "Enter quantity: ";
    cin >> rm.quantity;
    cout << "Enter unit cost: ";
    cin >> rm.unitCost;

    rawMaterials[rm.name] = rm;
    cout << " Raw material added.\n";

    monitorRawMaterials(); // Auto-monitor after addition
}

// ======= ADD PRODUCT =======
void addProduct() {
    Product p;
    cout << "Enter product name: ";
    cin >> p.name;

    int numMaterials;
    cout << "How many materials used? ";
    cin >> numMaterials;

    double totalMaterialCost = 0;
    for (int i = 0; i < numMaterials; i++) {
        string matName;
        int qty;
        cout << "Material name and quantity: ";
        cin >> matName >> qty;
        p.materialsUsed[matName] = qty;

        if (rawMaterials.find(matName) != rawMaterials.end()) {
            totalMaterialCost += qty * rawMaterials[matName].unitCost;
        } else {
            cout << " Warning: Material not found. Assuming unit cost = 0.\n";
        }
    }

    cout << "Enter direct labor cost: ";
    cin >> p.laborCost;

    p.totalCost = totalMaterialCost + p.laborCost;
    cout << " Total cost: $" << fixed << setprecision(2) << p.totalCost << endl;

    cout << "Enter selling price: ";
    cin >> p.sellingPrice;

    products[p.name] = p;
    cout << "Product added.\n";
}

// ======= SELL PRODUCT =======
void sellProduct() {
    string prodName;
    int quantity;
    cout << "Enter product name to sell: ";
    cin >> prodName;
    cout << "Enter quantity to sell: ";
    cin >> quantity;

    if (products.find(prodName) == products.end()) {
        cout << " Product not found.\n";
        return;
    }

    Product& p = products[prodName];

    // Check if enough raw materials available
    for (auto& m : p.materialsUsed) {
        string matName = m.first;
        int neededQty = m.second * quantity;
        if (rawMaterials.find(matName) == rawMaterials.end() || rawMaterials[matName].quantity < neededQty) {
            cout << "Not enough raw material: " << matName << "\n";
            return;
        }
    }

    // Deduct raw materials
    double totalMaterialCost = 0;
    for (auto& m : p.materialsUsed) {
        string matName = m.first;
        int usedQty = m.second * quantity;
        rawMaterials[matName].quantity -= usedQty;
        totalMaterialCost += usedQty * rawMaterials[matName].unitCost;
    }

    double totalLaborCost = p.laborCost * quantity;
    double totalCost = totalMaterialCost + totalLaborCost;
    double revenue = p.sellingPrice * quantity;
    double profit = revenue - totalCost;

    cout << fixed << setprecision(2);
    cout << "Sold " << quantity << " units of " << prodName << "\n";
    cout << "Total Cost: $" << totalCost << "\n";
    cout << "Total Revenue: $" << revenue << "\n";
    cout << "Profit: $" << profit << "\n";
}

// ======= GREEDY APPROACH: Highest Profit Product =======
void findMostProfitableProduct() {
    string bestProduct;
    double maxProfit = -1;

    for (const auto& pair : products) {
        double profit = pair.second.sellingPrice - pair.second.totalCost;
        if (profit > maxProfit) {
            maxProfit = profit;
            bestProduct = pair.first;
        }
    }

    if (!bestProduct.empty()) {
        cout << "Most Profitable Product: " << bestProduct << " (Profit: $" << maxProfit << ")\n";
    } else {
        cout << "No products available.\n";
    }
}

// ======= DYNAMIC PROGRAMMING: Optimize Profit Under Budget =======
void optimizeProductionDP() {
    int budget;
    cout << "Enter budget for production: ";
    cin >> budget;

    vector<string> productNames;
    vector<int> costs, profits;

    for (const auto& pair : products) {
        productNames.push_back(pair.first);
        costs.push_back(static_cast<int>(pair.second.totalCost));
        profits.push_back(static_cast<int>(pair.second.sellingPrice - pair.second.totalCost));
    }

    int n = costs.size();
    vector<vector<int>> dp(n + 1, vector<int>(budget + 1, 0));

    // Knapsack DP
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= budget; w++) {
            if (costs[i - 1] <= w) {
                dp[i][w] = max(dp[i - 1][w], profits[i - 1] + dp[i - 1][w - costs[i - 1]]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    cout << "Maximum profit under budget $" << budget << " is: $" << dp[n][budget] << endl;
}

// ======= SAVE TO FILE =======
void saveDataToFile() {
    ofstream outFile("furniture_inventory_report.txt");
    if (!outFile) {
        cout << " Error opening file for writing.\n";
        return;
    }

    outFile << "===== Raw Materials =====\n";
    for (auto& rm : rawMaterials) {
        outFile << rm.second.name << ": Quantity = " << rm.second.quantity
                << ", Unit Cost = $" << fixed << setprecision(2) << rm.second.unitCost << "\n";
    }

    outFile << "\n===== Products =====\n";
    for (auto& p : products) {
        outFile << "Product: " << p.second.name << "\n";
        outFile << "Materials Used:\n";
        for (auto& m : p.second.materialsUsed) {
            outFile << "  " << m.first << ": " << m.second << "\n";
        }
        outFile << "Labor Cost: $" << fixed << setprecision(2) << p.second.laborCost << "\n";
        outFile << "Selling Price: $" << fixed << setprecision(2) << p.second.sellingPrice << "\n";
        outFile << "Total Cost: $" << fixed << setprecision(2) << p.second.totalCost << "\n\n";
    }

    outFile.close();
    cout << " Data saved to furniture_inventory_report.txt\n";

    system("start furniture_inventory_report.txt");
}

// ======= MENU =======
void showMenu() {
    cout << "\n=== Furniture Company Menu ===\n";
    cout << "1. Add Raw Material\n";
    cout << "2. Add Product\n";
    cout << "3. Monitor Raw Materials\n";
    cout << "4. Sell Product\n";
    cout << "5. Find Most Profitable Product (Greedy)\n";
    cout << "6. Optimize Production (DP)\n";
    cout << "7. Save Data to File\n";
    cout << "8. Exit\n";
    cout << "==============================\n";
}

// ======= MAIN =======
int main() {
    int choice;
    do {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addRawMaterial(); break;
            case 2: addProduct(); break;
            case 3: monitorRawMaterials(); break;
            case 4: sellProduct(); break;
            case 5: findMostProfitableProduct(); break;
            case 6: optimizeProductionDP(); break;
            case 7: saveDataToFile(); break;
            case 8: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 8);

    return 0;
}
