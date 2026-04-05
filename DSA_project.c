// Student Names : Gagan Bhalavi(0801CS241056),
//                 Harshit Bhalavi(0801CS241057),
//                 Harshvardhan Mehra(0801CS241061)
// Assignment Number and Title : 14 (Project - E-Commerce Cart Manager)
// Date of Submission : 05/04/2026

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- PART 1: DATA STRUCTURES ---

typedef struct InventoryNode {
    int ProductId;
    char ProductName[50];
    float Price;
    int Stock; 
    struct InventoryNode *Left;
    struct InventoryNode *Right;
} InventoryNode;

typedef struct CartNode {
    int ProductId;
    char ProductName[50];
    float Price;
    int Quantity;
    struct CartNode *Next;
    struct CartNode *Prev;
} CartNode;

InventoryNode* InventoryRoot = NULL;
CartNode* CartHead = NULL;

// --- PART 2: INVENTORY FUNCTIONS  ---

InventoryNode* CreateProduct(int Id, char Name[], float Price, int Stock) {
    InventoryNode* NewNode = (InventoryNode*)malloc(sizeof(InventoryNode));
    NewNode->ProductId = Id;
    strcpy(NewNode->ProductName, Name);
    NewNode->Price = Price;
    NewNode->Stock = Stock;
    NewNode->Left = NewNode->Right = NULL;
    return NewNode;
}

InventoryNode* InsertProduct(InventoryNode* Root, int Id, char Name[], float Price, int Stock) {
    if (Root == NULL) return CreateProduct(Id, Name, Price, Stock);
    if (Id < Root->ProductId)
        Root->Left = InsertProduct(Root->Left, Id, Name, Price, Stock);
    else if (Id > Root->ProductId)
        Root->Right = InsertProduct(Root->Right, Id, Name, Price, Stock);
    return Root;
}

InventoryNode* SearchProduct(InventoryNode* Root, int Id) {
    if (Root == NULL || Root->ProductId == Id) return Root;
    if (Id < Root->ProductId) return SearchProduct(Root->Left, Id);
    return SearchProduct(Root->Right, Id);
}

void ViewProducts(InventoryNode* Root) {
    if (Root != NULL) {
        ViewProducts(Root->Left);
        printf("ID: %-5d | %-15s | Price: Rs. %-8.2f | Stock: %d\n", 
                Root->ProductId, Root->ProductName, Root->Price, Root->Stock);
        ViewProducts(Root->Right);
    }
}

// --- PART 3: CART FUNCTIONS  ---

void AddToCart(int Id, char Name[], float Price, int Qty) {
    CartNode* Temp = CartHead;
    while (Temp != NULL) {
        if (Temp->ProductId == Id) {
            Temp->Quantity += Qty;
            printf("\n[UPDATED] %s quantity in cart is now %d.", Name, Temp->Quantity);
            return;
        }
        Temp = Temp->Next; 
    }

    CartNode* NewNode = (CartNode*)malloc(sizeof(CartNode));
    NewNode->ProductId = Id;
    strcpy(NewNode->ProductName, Name);
    NewNode->Price = Price;
    NewNode->Quantity = Qty;
    NewNode->Next = CartHead;
    NewNode->Prev = NULL;

    if (CartHead != NULL) CartHead->Prev = NewNode;
    CartHead = NewNode;
    printf("\n[SUCCESS] Added %d unit(s) of %s to cart!", Qty, Name);
}

void UpdateCartQuantity(int Id, int NewQty) {
    CartNode* CTemp = CartHead;
    while (CTemp != NULL && CTemp->ProductId != Id) CTemp = CTemp->Next;

    if (CTemp == NULL) {
        printf("\n[ERROR] Product not found in your cart.");
        return;
    }

    InventoryNode* ITemp = SearchProduct(InventoryRoot, Id);
    int Difference = NewQty - CTemp->Quantity;

    if (Difference > ITemp->Stock) {
        printf("\n[LIMIT] Cannot update. Only %d more units available in shop.", ITemp->Stock);
    } else {
        ITemp->Stock -= Difference; 
        CTemp->Quantity = NewQty;   
        printf("\n[SUCCESS] Quantity updated to %d.", NewQty);
    }
}

void RemoveFromCart(int Id) {
    CartNode* Temp = CartHead;
    while (Temp != NULL && Temp->ProductId != Id) Temp = Temp->Next;

    if (Temp == NULL) {
        printf("\n[ERROR] Product not found in cart.");
        return;
    }

    InventoryNode* Inv = SearchProduct(InventoryRoot, Id);
    Inv->Stock += Temp->Quantity;

    if (Temp->Prev != NULL) Temp->Prev->Next = Temp->Next;
    else CartHead = Temp->Next;

    if (Temp->Next != NULL) Temp->Next->Prev = Temp->Prev;

    free(Temp);
    printf("\n[REMOVED] Product ID %d removed and stock returned to shop.", Id);
}

void AddSeveralProducts() {
    int Id, Qty;
    InventoryNode* Found;
    printf("\n--- ADDING TO CART (Enter 0 to stop) ---");
    while (1) {
        printf("\nEnter Product ID to add: ");
        if (scanf("%d", &Id) != 1) { while (getchar() != '\n'); continue; }
        if (Id == 0) break;

        Found = SearchProduct(InventoryRoot, Id);
        if (Found) {
            if (Found->Stock <= 0) {
                printf("[SORRY] %s is currently Out of Stock!\n", Found->ProductName);
                continue;
            }
            printf("Enter Quantity for %s (Available: %d): ", Found->ProductName, Found->Stock);
            scanf("%d", &Qty);
            if (Qty > Found->Stock) {
                printf("[LIMIT] Only %d units available.\n", Found->Stock);
            } else if (Qty > 0) {
                AddToCart(Found->ProductId, Found->ProductName, Found->Price, Qty);
                Found->Stock -= Qty;
            } else printf("[ERROR] Minimum quantity is 1.\n");
        } else printf("[ERROR] ID not found.\n");
    }
}

void ViewCart() {
    CartNode* Temp = CartHead;
    if (Temp == NULL) { printf("\nYour cart is empty!"); return; }
    printf("\n--- YOUR SHOPPING CART ---\n");
    while (Temp != NULL) {
        printf("ID: %d | %-10s | Price: %.2f | Qty: %d | Total: %.2f\n", 
                Temp->ProductId, Temp->ProductName, Temp->Price, Temp->Quantity, (Temp->Price * Temp->Quantity));
        Temp = Temp->Next;
    }
}

//--- PART 4: Billing ---
void Billing() {
    CartNode* Temp = CartHead;
    float SubTotal = 0;
    if (Temp == NULL) { printf("\nNothing to bill!"); return; }

    printf("\n********** FINAL BILL **********");
    while (Temp != NULL) {
        float Sub = Temp->Price * Temp->Quantity;
        printf("\n%-15s x %d = Rs. %.2f", Temp->ProductName, Temp->Quantity, Sub);
        SubTotal += Sub;

        CartNode* ToDelete = Temp;
        Temp = Temp->Next;
        free(ToDelete);
    }
    CartHead = NULL;

    float Discount = SubTotal * 0.10; // Calculate 10% discount
    float FinalPayable = SubTotal - Discount;

    printf("\n--------------------------------");
    printf("\nSub-Total:      Rs. %-10.2f", SubTotal);
    printf("\nDiscount (10%%): Rs. %-10.2f", Discount);
    printf("\n--------------------------------");
    printf("\nGRAND TOTAL:    Rs. %-10.2f", FinalPayable);
    printf("\n********************************\n");
}

// --- MAIN FUNCTION ---

int main() {
    InventoryRoot = InsertProduct(InventoryRoot, 101, "Laptop", 45000, 5);
    InventoryRoot = InsertProduct(InventoryRoot, 102, "Mouse", 500, 15);
    InventoryRoot = InsertProduct(InventoryRoot, 103, "Keyboard", 1200, 0);
    InventoryRoot = InsertProduct(InventoryRoot, 104, "Monitor", 8000, 3);
    InventoryRoot = InsertProduct(InventoryRoot, 105, "SmartWatch", 2500, 45);
    InventoryRoot = InsertProduct(InventoryRoot, 106, "Headphones", 1000, 35);
    InventoryRoot = InsertProduct(InventoryRoot, 107, "Tablet", 20000, 25);

    int Choice, Id, Qty;

    printf("=====================================================\n");
    printf("           E-COMMERCE AND CART MANAGER\n");
    printf("=====================================================\n");

    while (1) {
        printf("\n********** E-COMMERCE MENU **********");
        printf("\n1. View Products\n2. Add To Cart\n3. View Cart");
        printf("\n4. Update Quantity\n5. Remove Item\n6. Billing\n7. Exit");
        printf("\nEnter Choice: ");
        
        if (scanf("%d", &Choice) != 1) { while (getchar() != '\n'); continue; }

        switch (Choice) {
            case 1: ViewProducts(InventoryRoot); break;
            case 2: AddSeveralProducts(); break;
            case 3: ViewCart(); break;
            case 4: 
                printf("Enter ID to update: "); scanf("%d", &Id);
                printf("Enter New Quantity: "); scanf("%d", &Qty);
                UpdateCartQuantity(Id, Qty);
                break;
            case 5: 
                printf("Enter ID to remove: "); scanf("%d", &Id);
                RemoveFromCart(Id);
                break;
            case 6: Billing(); break;
            case 7: 
                printf("\nThank you for visiting! Have a great day!\n");
                exit(0);
            default: printf("\nInvalid Selection!");
        }
    }
    return 0;
}