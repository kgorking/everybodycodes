import std;
import gs;
import ebc.aes;
#include "aes_decrypt.hpp"

auto to_bytes = [](std::string_view str) {
    return str
        | std::views::transform([](char c) { return static_cast<const uint8>(c); })
        | std::ranges::to<std::vector>();
};

static std::vector<uint8> to_bytes_from_hex(std::string_view hexstr) {
    std::vector<uint8> bytes;
    for (uint64 i = 0; i < hexstr.size(); i += 2) {
        std::string_view hex = hexstr.substr(i, 2);
        uint8 val = 0;
        std::from_chars(hex.data(), hex.data() + hex.size(), val, 16);
        bytes.push_back(val);
    }
    return bytes;
}

static sequence<uint8> from_hex(string hexstr) {
    while (hexstr.size() >= 2) {
        uint8 val = 0;
        std::from_chars(hexstr.data(), hexstr.data() + 2, val, 16);
        co_yield val;
        hexstr.remove_prefix(2);
    }
}

test aes_decrypt_test = []{
    auto key = to_bytes(">5]kqHC_eCb|lip%YK&&VYWDZIl,h3x0");
    auto encrypted = to_bytes_from_hex("c3cd2d32e37588ae36a5a13fb7f3f69faa5d4b5d05eee4f63ab26ddfd4a5369c9124d9bbe7d7e676526ae2c085e19fac93cc0f4ab46193d26b9f16ec53a0da4f96d944ca915cbd052c4177880b927549491250c169d4cb1062e464bfacceabcdf3cf303e9a5b51fe3da59b54ac88f5e69f6d95ef074c4ddd6911192f86b4b1692deca4a92273adb811e12a433f70cd002901b3ee32bddf59df9929b00507b43885fa46722ec424977e81d9909673e51d3f6955f299b66f90021a8d4b6a1685790a8aee385dd29bbc1cc1a91661512236073b1c67a120040125f581bf89007a68b1d83da695fadf983b7f408e992422e6c41b280d2d11fb6beca5064ffb5bc557806e3ebae4f8787105e51810d260ea71f1157a3c9122c00815eab06aa7cf97a1a50823d826beaa03ee2d1ba760d1c89ef536dff3d45a27b5fdf6ae7a8fca8a774825db82a4704442df607218f294b8aa5960df2aa3eefcc3236182720df799e4");
    auto plaintext = aes::decrypt(key, encrypted);
    auto text = std::string_view(reinterpret_cast<const char*>(plaintext.data()), plaintext.size());
    constexpr std::string_view expected = "1,2,3,4,5,6,7,8,9,10,11,12,15,17,18,20,21,22,25,26,30,34,37,40,41,44,46,47,48,49,50,52,55,60,61,67,70,77,78,80,84,85,87,88,89,90,94,98,99,100,116,130,157,174,182,186,205,225,263,268,330,382,387,394,413,441,467,471,477,519,532,551,575,578,614,622,629,632,640,648,651,665,682,708,751,784,799,816,824,826,828,842,844,852,856,859,912,968,970,990";
    test::equals(expected, text);
};

test aes_decrypt2_test = []{
    string key = ">5]kqHC_eCb|lip%YK&&VYWDZIl,h3x0";
    auto bytes = from_hex("c3cd2d32e37588ae36a5a13fb7f3f69faa5d4b5d05eee4f63ab26ddfd4a5369c9124d9bbe7d7e676526ae2c085e19fac93cc0f4ab46193d26b9f16ec53a0da4f96d944ca915cbd052c4177880b927549491250c169d4cb1062e464bfacceabcdf3cf303e9a5b51fe3da59b54ac88f5e69f6d95ef074c4ddd6911192f86b4b1692deca4a92273adb811e12a433f70cd002901b3ee32bddf59df9929b00507b43885fa46722ec424977e81d9909673e51d3f6955f299b66f90021a8d4b6a1685790a8aee385dd29bbc1cc1a91661512236073b1c67a120040125f581bf89007a68b1d83da695fadf983b7f408e992422e6c41b280d2d11fb6beca5064ffb5bc557806e3ebae4f8787105e51810d260ea71f1157a3c9122c00815eab06aa7cf97a1a50823d826beaa03ee2d1ba760d1c89ef536dff3d45a27b5fdf6ae7a8fca8a774825db82a4704442df607218f294b8aa5960df2aa3eefcc3236182720df799e4");
    auto text = aes::decrypt2(key, std::move(bytes)).to<string>();
    constexpr std::string_view expected = "1,2,3,4,5,6,7,8,9,10,11,12,15,17,18,20,21,22,25,26,30,34,37,40,41,44,46,47,48,49,50,52,55,60,61,67,70,77,78,80,84,85,87,88,89,90,94,98,99,100,116,130,157,174,182,186,205,225,263,268,330,382,387,394,413,441,467,471,477,519,532,551,575,578,614,622,629,632,640,648,651,665,682,708,751,784,799,816,824,826,828,842,844,852,856,859,912,968,970,990";
    test::equals(expected, text);
};
