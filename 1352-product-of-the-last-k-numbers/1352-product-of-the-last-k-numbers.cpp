class ProductOfNumbers {
    vector<int> pref;   // pref[i] = product of the numbers since the last zero, pref[0] = 1
public:
    ProductOfNumbers() {
        pref.push_back(1);
    }

    void add(int num) {
        if (num == 0) {
            pref.clear();
            pref.push_back(1);
        } else {
            pref.push_back(pref.back() * num);
        }
    }

    int getProduct(int k) {
        int sz = pref.size();
        if (k >= sz) return 0;                 // window includes a zero
        return pref.back() / pref[sz - 1 - k];
    }
};