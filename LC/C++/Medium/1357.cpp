// product[i] and price[i]
// product[i] and amount[i]
// total price = price[i] * amount[i] for all i

class Cashier {
    int n_;
    int nthCustomer_;
    int discount_;
    
    int prodPrices_[201]{};
    
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n_{n}, nthCustomer_{0}, discount_{discount} {
            for (size_t i = 0; i < products.size(); ++i) {
                prodPrices_[products[i]] = prices[i];
            }
        }
    
    double getBill(vector<int> product, vector<int> amount) {
        nthCustomer_++;

        double total = 0;
        for (size_t i = 0; i < product.size(); ++i) {
            total += prodPrices_[product[i]] * amount[i];
        }

        if (nthCustomer_ == n_) {
            nthCustomer_ = 0;
            total *= ((100 - discount_) / 100.0);
        }

        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */