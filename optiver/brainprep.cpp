#include <optional>
#include <string>
#include <utility>
#include <vector>

class ScoreBoard {
public:
    using Name = std::string;
    using Ranking = std::vector<std::pair<Name, int>>;

    /*
        addPlayer
        빈 이름 또는 중복 이름이면 false
        새 플레이어의 점수는 0
    */
    bool addPlayer(const Name& name) {
        if (name.size() == 0) return false; 
        
    }

    /*
        recordScore
        존재하는 플레이어의 점수에 delta를 더함
        존재하지 않으면 false
        delta는 음수여도 됨
    */
    bool recordScore(const Name& name, int delta) {

    }

    /*
        playerScore
        존재하면 현재 점수 반환
        없으면 std::nullopt
    */
    std::optional<int> playerScore(const Name& name) const; {

    }


    /*
        topPlayers(k)
        점수 내림차순
        동점이면 이름 오름차순
        최대 k명만 반환
        k <= 0이면 빈 vector
        unordered_map 순서에 의존하면 안 됨
    */
    Ranking topPlayers(int k) const {

    }
};