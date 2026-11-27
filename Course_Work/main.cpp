#include "vector_3.cpp"
#include <iostream>
#include <string>
#include <algorithm>

int main()
{
    vector<std::string> meme_cats;
    meme_cats.push_back("Uncle Bao");
    meme_cats.push_back("Mao Mao");
    meme_cats.push_back("Rigby");
    meme_cats.push_back("Khalib Kashimiri");
    meme_cats.push_back("Mr. Who");

    std::sort(meme_cats.begin(), meme_cats.end(), [](const std::string &lhs, const std::string &rhs)
              { return lhs.length() > rhs.length(); });

    meme_cats.pull_back();

    for (int i = 0; i < meme_cats.size(); ++i)
    {
        std::cout << meme_cats[i] << std::endl;
    }

    return 0;
}