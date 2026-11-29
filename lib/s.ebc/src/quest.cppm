export module ebc.quest;
import std;
import gs;
import ebc.aes;

using kvmap = std::unordered_map<string, string>;

export struct quest_sample {
    string input1, input2, input3;
    string answer1, answer2, answer3;
};

export template<int Event, int Quest>
struct quest {
    string input1, input2, input3;
    string answer1, answer2, answer3;

    quest() {
        kvmap kv = read_user_info();
        kv.merge(read_input_notes(kv["seed"]));
        kv.merge(read_decryption_keys());

        input1 = decode_input('1', kv).to<string>();
        if (kv.contains("key2")) input2 = decode_input('2', kv).to<string>();
        if (kv.contains("key3")) input3 = decode_input('3', kv).to<string>();

        if (kv.contains("answer1")) answer1 = kv["answer1"];
        if (kv.contains("answer2")) answer2 = kv["answer2"];
        if (kv.contains("answer3")) answer3 = kv["answer3"];
    }

private:
    static string session_cookie_header() {
    #ifdef _MSC_VER
    #pragma warning(push)
    #pragma warning(disable: 4996) // std::getenv is flagged as unsafe by MSVC
    #endif
        char const* token = std::getenv("EVERYBODY_CODES_SESSION");
    #ifdef _MSC_VER
    #pragma warning(pop)
    #endif

        if (!token || *token == '\0')
            throw std::runtime_error("EVERYBODY_CODES_SESSION is not set");

        return fmt("Cookie: everybody-codes={}", token);
    }

    static kvmap read_json_values(string url) {
        bool in_quotes = false;
        char last_char = 0;
        string const zeroes = "},:";

        auto options = http::request_options{session_cookie_header()};
        return http::stream_text(url, options)
            .where([&](char c) {
                if (std::exchange(last_char, c) != '\\' && c == '\"') {
                    in_quotes = !in_quotes;
                    return false;
                }
                return in_quotes || c != '{';
            })
            .map([&](char c) {
                return (!in_quotes && zeroes.find(c) != -1) ? '\0' : c;
            })
            .split<string>('\0')
            .chunk<2>()
            .to<kvmap>();
    }

    static kvmap read_user_info() {
        return read_json_values("https://api.everybody.codes/user/me");
    }

    static kvmap read_input_notes(string seed) {
        string input_url = fmt("https://everybody.codes/assets/{}/{}/input/{}.json", Event, Quest, seed);
        return read_json_values(input_url);
    }

    static kvmap read_decryption_keys() {
        string decryption_keys_url = fmt("https://api.everybody.codes/event/{}/quest/{}", Event, Quest);
        return read_json_values(decryption_keys_url);
    }

    static uint8 hexvalue(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        else if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        else throw std::invalid_argument("Invalid hex value");
    }

    static uint8 stohex(char l, char h) {
        return (hexvalue(l) << 4) | hexvalue(h);
    }

    static sequence<uint8> from_hex(string hexstr) {
        while (hexstr.size() >= 2) {
            co_yield stohex(hexstr.data()[0], hexstr.data()[1]);
            hexstr.remove_prefix(2);
        }
    }

    static auto decode_input(char input, kvmap const& kv) {
        char szinput[] = "0";
        char szkey[] = "key0";
        szinput[0] = input;
        szkey[3] = input;
        return aes::decrypt2(kv.at(szkey), from_hex(kv.at(szinput)));
    }
};
