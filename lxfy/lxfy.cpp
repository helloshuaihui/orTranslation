#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>

#include <ctranslate2/translator.h>
#include <sentencepiece_processor.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// ======================
// Tokenizer
// ======================
class Tokenizer {
public:
    bool load(const string& model_dir) {
        if (!sp_src.Load(model_dir + "/source.spm").ok()) {
            cerr << "加载 source.spm 失败\n";
            return false;
        }

        if (!sp_tgt.Load(model_dir + "/target.spm").ok()) {
            cerr << "加载 target.spm 失败\n";
            return false;
        }

        return true;
    }

    vector<string> encode(const string& text) {
        vector<string> pieces;
        sp_src.Encode(text, &pieces);

        vector<string> tokens;
        tokens.push_back("<s>");
        tokens.insert(tokens.end(), pieces.begin(), pieces.end());
        tokens.push_back("</s>");

        return tokens;
    }

    string decode(const vector<string>& tokens) {
        vector<string> pieces;

        for (auto& t : tokens) {
            if (t == "<s>" || t == "</s>" || t == "<pad>")
                continue;
            pieces.push_back(t);
        }

        string output;
        sp_tgt.Decode(pieces, &output);
        return output;
    }

private:
    sentencepiece::SentencePieceProcessor sp_src;
    sentencepiece::SentencePieceProcessor sp_tgt;
};

// ======================
// Main
// ======================
int main() {
    system("chcp 65001");
    try {
        string model_dir = "C:/Users/hi/Desktop/lxfy/out/build/x64-Release/lxfy/opus-mt-zh-en";

        // 1. Tokenizer
        Tokenizer tok;
        if (!tok.load(model_dir)) {
            cerr << "Tokenizer 初始化失败\n";
            return -1;
        }

        // 2. Translator
        ctranslate2::Translator translator(model_dir);

        string input = u8"我开车去过很多地方，但那是我这辈子最不靠谱的一次旅行，手握一份地图，在铺满大雪的高速公路上飞驰，向南，一直向南。像是盛大的逃亡，如果我当时手里有一把吉他，我一定会缩在车座里拨铉歌唱。但我没有，所以我在车内音响的高唱声打开窗户，让风吹进来吹乱我的头发，在饮料杯架上架了最大杯的可乐，把我的手肘架在车窗上，单手握着方向盘，逆着迎面来的时速九十英里的风，一直向南。";

        // 3. encode
        auto tokens = tok.encode(input);

        cout << "=== Tokens ===\n";
        for (auto& t : tokens)
            cout << t << " ";
        cout << "\n";

        // 4. translate
        ctranslate2::TranslationOptions opt;
        opt.beam_size = 4;

        auto results = translator.translate_batch({ tokens }, opt);

        // 5. decode
        string output = tok.decode(results[0].hypotheses[0]);

        cout << "输入: " << input << endl;
        cout << "输出: " << output << endl;
    }
    catch (const exception& e) {
        cerr << "错误: " << e.what() << endl;
        return -1;
    }

    return 0;
}