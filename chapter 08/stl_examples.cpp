// STL examples - Chapter 8 - Beginning C++ Game Programming, 4th Edition
//
// A plain console program (NO SFML) that demonstrates references and the
// Standard Template Library. You can paste any of these sections into a
// blank Console App and run it to see the output for yourself.

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <optional>

int main()
{
	std::cout << "--- References ---\n";
	int score = 100;
	int& scoreRef = score;   // scoreRef is another name for score
	scoreRef = 200;          // changes score too
	std::cout << "score is now " << score << "\n";

	std::cout << "\n--- vector: add and read ---\n";
	std::vector<int> scores;
	scores.push_back(100);
	scores.push_back(250);
	scores.push_back(75);
	std::cout << "there are " << scores.size() << " scores\n";
	std::cout << "the first one is " << scores[0] << "\n";

	std::cout << "\n--- vector: change each by reference ---\n";
	for (int& s : scores)
	{
		s += 10;   // the & means this changes the real element
	}
	std::cout << "scores are now: ";
	for (int s : scores)
	{
		std::cout << s << " ";
	}
	std::cout << "\n";

	std::cout << "\n--- algorithms ---\n";
	std::sort(scores.begin(), scores.end());
	std::cout << "sorted: ";
	for (int s : scores) { std::cout << s << " "; }
	std::cout << "\n";

	auto big = std::count_if(scores.begin(), scores.end(),
		[](int s) { return s > 100; });
	std::cout << big << " scores are above 100\n";

	auto found = std::find(scores.begin(), scores.end(), 110);
	if (found != scores.end())
	{
		std::cout << "found a score of 110\n";
	}

	std::erase_if(scores, [](int s) { return s < 100; });
	std::cout << "after removing scores below 100: ";
	for (int s : scores) { std::cout << s << " "; }
	std::cout << "\n";

	std::cout << "\n--- map: look up by name ---\n";
	std::map<std::string, int> highScores;
	highScores["Alice"] = 100;
	highScores["Bob"] = 250;
	std::cout << "Alice scored " << highScores["Alice"] << "\n";

	if (highScores.find("Carol") == highScores.end())
	{
		std::cout << "Carol has no score yet\n";
	}

	std::cout << "everyone's scores:\n";
	for (const auto& [name, sc] : highScores)   // structured bindings
	{
		std::cout << "  " << name << " -> " << sc << "\n";
	}

	std::cout << "\n--- optional: maybe a value ---\n";
	std::optional<int> maybe = 42;
	if (maybe)
	{
		std::cout << "maybe holds " << *maybe << "\n";
	}

	return 0;
}
