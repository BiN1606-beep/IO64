#include <iostream>
#include <cstdint>
#include <vector>
#include <stack>
#include <array>

namespace IO64 {
    class VM {
        public:

            union Word {
                int64_t i;
                double f;

                Word() : i(0) {}
                Word(int64_t x) : i(x) {}
                Word(int x) : i(x) {}
                Word(double x) : f(x) {}

            };

            struct ROM {
                struct Instr {
                    uint8_t o;
                    uint8_t i;
                    Word oA = 0;
                    Word iA = 0;
                };

                struct Import {
                    void * function;
                    uint64_t id;
                };

                std::vector<Instr> program;
                std::vector<Import> imports;
            };

            typedef Word (*Out)(VM&);
            typedef void (*IN )(VM&, Word);



        private:

            struct DecodedLine {
                Out o;
                In  i;
                Word oA;
                Word iA;
            };

            size_t pc = 0;
            Word opa = 0;
            Word opb = 0;

            std::vector<Word> vec;
            std::vector<std::vector<Word>> frames;
            std::stack<Word> stack;

            //int imports;
            


            std::array<Out, 256> outputs;
            std::array<In , 256> inputs;

            std::unique_ptr<DecodedLine[]> program;
    };
};



int main(int argv, char ** argc) {
    std::cout<<"Hello, world!\n";


    {
        char tmp;
        std::cout<<"enter anything to exit: ";
        std::cin>>tmp;
    }
    return 0;
}
