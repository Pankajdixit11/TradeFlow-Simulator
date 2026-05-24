#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

class Order {
public:
    int id;
    string type;
    double price;
    int quantity;

    Order(int i, string t, double p, int q) {
        id = i;
        type = t;
        price = p;
        quantity = q;
    }
};

// Buy Comparator (Max Heap)
class BuyCompare {
public:
    bool operator()(Order a, Order b) {
        return a.price < b.price;
    }
};

// Sell Comparator (Min Heap)
class SellCompare {
public:
    bool operator()(Order a, Order b) {
        return a.price > b.price;
    }
};

class MatchingEngine {
private:
    priority_queue<Order, vector<Order>, BuyCompare> buyOrders;
    priority_queue<Order, vector<Order>, SellCompare> sellOrders;

public:
    void placeOrder(Order order) {

        if(order.type == "BUY") {
            buyOrders.push(order);
        }
        else {
            sellOrders.push(order);
        }

        matchOrders();
    }

    void matchOrders() {

        while(!buyOrders.empty() && !sellOrders.empty()) {

            Order buy = buyOrders.top();
            Order sell = sellOrders.top();

            if(buy.price >= sell.price) {

                int tradedQty = min(buy.quantity, sell.quantity);

                cout << "TRADE EXECUTED -> ";
                cout << "Price: " << sell.price;
                cout << " Quantity: " << tradedQty << endl;

                buyOrders.pop();
                sellOrders.pop();

                buy.quantity -= tradedQty;
                sell.quantity -= tradedQty;

                if(buy.quantity > 0)
                    buyOrders.push(buy);

                if(sell.quantity > 0)
                    sellOrders.push(sell);
            }
            else {
                break;
            }
        }
    }

    void displayOrderBook() {

        priority_queue<Order, vector<Order>, BuyCompare> tempBuy = buyOrders;
        priority_queue<Order, vector<Order>, SellCompare> tempSell = sellOrders;

        cout << "\n===== BUY ORDERS =====\n";
        while(!tempBuy.empty()) {
            Order o = tempBuy.top();
            tempBuy.pop();

            cout << "ID: " << o.id
                << " Price: " << o.price
                << " Qty: " << o.quantity << endl;
        }

        cout << "\n===== SELL ORDERS =====\n";
        while(!tempSell.empty()) {
            Order o = tempSell.top();
            tempSell.pop();

            cout << "ID: " << o.id
                << " Price: " << o.price
                << " Qty: " << o.quantity << endl;
        }
    }
};

int main() {

    MatchingEngine engine;

    engine.placeOrder(Order(1, "BUY", 100.5, 10));
    engine.placeOrder(Order(2, "BUY", 101.0, 5));

    engine.placeOrder(Order(3, "SELL", 99.5, 7));
    engine.placeOrder(Order(4, "SELL", 100.0, 6));

    engine.displayOrderBook();

    return 0;
}