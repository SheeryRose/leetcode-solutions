class Solution {
public:
    bool canAliceWin(int n) {
     int take = 10;
        bool alice = true;
        while (n >= take && take > 0) {
            n -= take;
            take--;
            alice = !alice;
        }
        return !alice;   // the player to move is the one who can't, so the other wins
    }
};   
    