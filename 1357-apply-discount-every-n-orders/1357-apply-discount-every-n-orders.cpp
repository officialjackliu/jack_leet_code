class Cashier {
private: 
    int order = 1;  // order is a index 1 based
    int n_ = 0; 
    int discount_ = 0;
    vector<int> products_; 
    vector<int> prices_;
    unordered_map<int, double> map_; // record customer purchase items (item number and amount)
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        // use index "i" to refer to products[i] and prices[i] 
        n_ = n;
        discount_ = discount;
        for (int i = 0; i < products.size(); i++) {
            map_[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double total = 0.0; 
        // cout << "on " << order << " customer" << endl;
        for (int i = 0; i < product.size(); i++) {
            double bill = 0.0;
            int order_id = product[i];
            double amount_ = static_cast<double>(amount[i]);
            bill = amount_ * map_[order_id];
            // cout << "   item id is " << order_id << "   single item price is " << map_[order_id]  << "  and number of order is " << amount_; 
            // double bill = amount_ * map_[order_id];
            // discount apply when order is multiple of n 
            if (order != 0 && order % n_ == 0) {
                
                bill = bill * ((100.0 - discount_ * 1.0) / 100.0);
                //cout << "discount !  and bill for this item is " << bill << "   " << "discount is " <<  discount_;  
            }
            total += bill;
        }
        
        
        
        // complete one order
        order++;
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */