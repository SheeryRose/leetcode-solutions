class Cashier {
    int n, discount, count;
    vector<int> price;   // price[id]

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount), count(0), price(201, 0) {
        for (size_t i = 0; i < products.size(); i++)
            price[products[i]] = prices[i];
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        long long bill = 0;
        for (size_t i = 0; i < product.size(); i++)
            bill += (long long)amount[i] * price[product[i]];

        if (count % n == 0)
            return bill * (100 - discount) / 100.0;
        return (double)bill;
    }
};