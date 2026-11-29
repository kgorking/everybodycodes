import gs;
import std;
import ebc.quest;
import ebc.converters;

auto xf1 = [](uint64 n) { return n*n; };
auto xf2 = [](uint64 n) { return 4*n - 4; };
auto xf3 = [](uint64 n) { return (n&1) ? n*n - 1 : 0; };

uint64 part_x(Span<uint64> auto const& input, int i, auto fn) {
    uint64 sum = 0;
    for (uint64 const value : input) {
        // Find the lower bound
        uint64 x = fn(i);
        while (x < value) {
            i += 1;
            x = fn(i);
        }

        sum += x - value;
    }
    return sum;
}

test pinecones_for_outposts_sample = [] {
    constexpr auto sample = "3,11,12,16,24,25";
    auto const data = quest_sample{
        sample,sample,sample,
        "11", "9", "61"
    };

    test::equals(data.answer1.to_int_or_default<uint64>(), part_x(conv::to_vec(data.input1), 1, xf1));
    test::equals(data.answer2.to_int_or_default<uint64>(), part_x(conv::to_vec(data.input2), 3, xf2));
    test::equals(data.answer3.to_int_or_default<uint64>(), part_x(conv::to_vec(data.input3), 3, xf3));
};

test pinecones_for_outposts = [] {
    auto const data = quest<2026, 1>{};
    test::equals(data.answer1.to_int_or_default<uint64>(), part_x(conv::to_vec(data.input1), 1, xf1));
    test::equals(data.answer2.to_int_or_default<uint64>(), part_x(conv::to_vec(data.input2), 3, xf2));
    test::equals(data.answer3.to_int_or_default<uint64>(), part_x(conv::to_vec(data.input3), 3, xf3));
};
