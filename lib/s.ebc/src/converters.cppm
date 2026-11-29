export module ebc.converters;
import std;
import gs;

export namespace conv {
    template<std::integral I = uint64>
    std::vector<I> to_vec(string input) {
        return input
            .split(',')
            .map([](string s) {
                I val{};
                std::from_chars(s.data(), s.data() + s.size(), val, 10);
                return val;
            })
            .template to<std::vector>();
    }
}
