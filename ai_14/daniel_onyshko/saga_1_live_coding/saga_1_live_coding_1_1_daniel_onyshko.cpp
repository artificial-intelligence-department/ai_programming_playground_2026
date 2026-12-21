#include <iostream>
#include <string>
using namespace std;
enum TagMask : int {
    tag_gluten_free= 1,
    tag_lactose_free = 2,
    tag_vegan = 4,
    tag_organic = 8
};

static string to_binarnux(int value) {
    string bits;
    bits.reserve(4);
    for (int shift = 3; shift >= 0; --shift) {
        int bit = (value >> shift) & 1;
        bits.push_back(bit == 1 ? '1' : '0');
    }
    return bits;
}

static int count_bits(int value) {
    int count = 0;
    for (int shift = 0; shift < 4; ++shift) {
        count += (value >> shift) & 1;
    }
    return count;
}

int main() {
    int m = 0;
    int f = 0;
    if (!(cin >> m >> f)) {
        return 0;
    }

    const int mask_all_four = tag_gluten_free | tag_lactose_free | tag_vegan | tag_organic;

    int m4 = m & mask_all_four;
    int f4 = f & mask_all_four;

    int matched = m4 & f4;
    int missing = f4 & (~m4 & mask_all_four);

    cout << to_binarnux(m4) << '\n';
    cout << count_bits(matched) << '\n';
    cout << (missing == 0 ? "YES" : "NO") << '\n';
    cout << to_binarnux(missing) << '\n';

    return 0;
}