class Cashier {
    int n;
    int count = 0;
    double discountFactor;
    int price[201] = {0};
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) : n(n), discountFactor((100.0 - discount) / 100.0){
        for (int i = 0; i < products.size(); ++i) {
            price[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double total = 0.0;
        for (int i = 0; i < product.size(); ++i) {
            total += price[product[i]] * amount[i];
        }
        if (++count == n) {
            count = 0;
            total *= discountFactor;
        }
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
