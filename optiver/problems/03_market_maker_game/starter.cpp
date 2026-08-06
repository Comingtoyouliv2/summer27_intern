#include <algorithm>
#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class MarketMakerGame {
public:
    explicit MarketMakerGame(double startingCash = 1000.0) : startingCash_(startingCash) {}

    /*
        std::unordered_map<std::string, Portfolio> portfolios_;
        std::unordered_map<std::string, Quote> pendingQuotes_;
        std::vector<double> priceHistory_;
    */

    bool addPlayer(const std::string& name) {
        // TODO 1: reject empty or duplicate names; create a flat portfolio.
        if (name.size() == 0) return false;
        if (portfolios_.find(name) != portfolios_.end()) return false;

        portfolios_[name].cash = startingCash_;
        portfolios_[name].inventory = 0;

        return true;
    }


    /*
        std::unordered_map<std::string, Portfolio> portfolios_;
        std::unordered_map<std::string, Quote> pendingQuotes_;
        std::vector<double> priceHistory_;
    */
    bool submitQuote(const std::string& name,
                     double bid,
                     double ask,
                     int size) {
        // TODO 2: validate the player and quote, then store/overwrite its pending quote 
        // without changing the portfolio.
        
        if(portfolios_.find(name) == portfolios_.end()) {return false;}

        if(!validQuote(bid,ask,size)) return false; 

        pendingQuotes_[name] = Quote{bid, ask, size}; 
        return true;
    }

    // std::vector<double> priceHistory_;
    bool tick(double midPrice) {
        // TODO 3: validate midPrice, execute every pending quote at the mid, clear the pending quotes,
        // and record the successful round.
        
        if (!validPrice(midPrice)) return false;

        for(auto& [name, quote] : pendingQuotes_) {
            Portfolio& pf = portfolios_[name];

            if (quote.bid >= midPrice) {
                executeBuy(pf, midPrice, quote.size);
            }

            if (quote.ask <= midPrice) {
                executeSell(pf, midPrice, quote.size);
            }
        }

        priceHistory_.push_back(midPrice);
        pendingQuotes_.clear();

        return true;
    }

    /*
        std::unordered_map<std::string, Portfolio> portfolios_;
        std::unordered_map<std::string, Quote> pendingQuotes_;
        std::vector<double> priceHistory_;
    */
    std::optional<double> playerPnL(const std::string& name, double markPrice) const {
        // TODO 4: return cash + inventory * markPrice - starting cash.
        // Unknown players and invalid mark prices return std::nullopt.

        if (portfolios_.find(name) == portfolios_.end()) return std::nullopt;
        if (!validPrice(markPrice)) return std::nullopt;

        double currentCash = portfolios_.at(name).cash;
        int inv = portfolios_.at(name).inventory;
        
        return currentCash + (inv * markPrice) - startingCash_; 
    }

    /*
        std::unordered_map<std::string, Portfolio> portfolios_;
        std::unordered_map<std::string, Quote> pendingQuotes_;
        std::vector<double> priceHistory_;
    */
    std::vector<std::string> leaderboard(double markPrice) const {
        // TODO 5: return all player names sorted by descending P&L, breaking
        // ties lexicographically. Invalid mark prices return an empty vector.
        if (!validPrice(markPrice)) return {};

        std::vector<std::pair<double, std::string>> scored; 
        scored.reserve(portfolios_.size());

        // What's needed here: compute each player's PnL,
        // then sort by the right value inside.
        for(const auto& [name, pf] : portfolios_) {
            scored.emplace_back(pf.cash + pf.inventory * markPrice - startingCash_, name);
            // emplace_back: constructs the pair in place instead of copying it in.
            // Mostly used when inserting a struct/pair.
        }

        std::sort(scored.begin(), scored.end(),
                // a, b is an element needs to be sorted
                // compare the when two PnL is the same, and sort lexicographically
                 [](const auto& a, const auto& b) {
                    if (a.first != b.first) return a.first > b.first;
                    return a.second < b.second;
                 });

        std::vector<std::string> result;
        result.reserve(scored.size());
        // since name is not in a need, so just moved 
        for (auto& [pnl, name] : scored) result.push_back(std::move(name));

        return result;
    }

private:
    struct Quote {
        double bid = 0.0;
        double ask = 0.0;
        int size = 0;
    };

    struct Portfolio {
        double cash = 0.0;
        int inventory = 0;
    };

    double startingCash_;
    std::unordered_map<std::string, Portfolio> portfolios_;
    std::unordered_map<std::string, Quote> pendingQuotes_;
    std::vector<double> priceHistory_; // 

    static bool validPrice(double price) {
        return std::isfinite(price) && price > 0.0;
    }

    static bool validQuote(double bid, double ask, int size) {
        return validPrice(bid) && validPrice(ask) && size > 0;
    }

    /*  
        static: Callable function without declaring an object
    */
    static void executeBuy(Portfolio& portfolio,
                           double price,
                           int size) {
        // TODO 6: buy only when cash is sufficient.
        if (!validPrice(price) || size < 0) return;

        const double cost = price * size;
        
        if (!std::isfinite(cost) || portfolio.cash < cost) {
            return ;
        }

        portfolio.cash -= cost;
        portfolio.inventory += size;
    }

    static void executeSell(Portfolio& portfolio,
                            double price,
                            int size) {
        // TODO 7: sell only when inventory is sufficient.
        if (!validPrice(price) || size <= 0) return;
        
        const double cost = price * size;

        if(!std::isfinite(cost) || portfolio.inventory < size) return; 

        portfolio.inventory -= size;
        portfolio.cash += cost;
    }
};

namespace {

template <typename T>
void expectEqual(const T& actual, const T& expected,
                 const std::string& name, int& failures) {
    if (actual == expected) {
        std::cout << "[PASS] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << '\n';
        ++failures;
    }
}

void expectNear(const std::optional<double>& actual,
                const std::optional<double>& expected,
                const std::string& name, int& failures) {
    const bool same = actual.has_value() == expected.has_value() &&
                      (!actual || std::abs(*actual - *expected) < 1e-9);
    if (same) {
        std::cout << "[PASS] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << '\n';
        ++failures;
    }
}

void basicTrading(int& failures) {
    MarketMakerGame game(1000.0);
    expectEqual(game.addPlayer("alice"), true, "basic/add", failures);
    expectEqual(game.submitQuote("alice", 101.0, 105.0, 5),
                 true, "basic/quote-buy", failures);
    expectEqual(game.tick(100.0), true, "basic/tick-buy", failures);
    expectNear(game.playerPnL("alice", 110.0), 50.0,
               "basic/mark-after-buy", failures);

    expectEqual(game.submitQuote("alice", 105.0, 109.0, 5),
                 true, "basic/quote-sell", failures);
    expectEqual(game.tick(110.0), true, "basic/tick-sell", failures);
    expectNear(game.playerPnL("alice", 110.0), 50.0,
               "basic/realized-pnl", failures);
}

void validationAndLimits(int& failures) {
    MarketMakerGame game(100.0);
    expectEqual(game.addPlayer("bob"), true, "valid/add", failures);
    expectEqual(game.addPlayer("bob"), false, "valid/duplicate", failures);
    expectEqual(game.submitQuote("unknown", 1.0, 2.0, 1),
                 false, "valid/unknown-quote", failures);
    expectEqual(game.submitQuote("bob", 1.0, 2.0, 0),
                 false, "valid/zero-size", failures);
    expectEqual(game.tick(0.0), false, "valid/nonpositive-mid", failures);
    expectNear(game.playerPnL("unknown", 10.0), std::nullopt,
               "valid/unknown-pnl", failures);

    expectEqual(game.submitQuote("bob", 11.0, 12.0, 10),
                 true, "limits/quote", failures);
    expectEqual(game.tick(11.0), true,
                 "limits/insufficient-cash-skips-trade", failures);
}

void leaderboardAndCrossedQuote(int& failures) {
    MarketMakerGame game(1000.0);
    game.addPlayer("zeta");
    game.addPlayer("alpha");
    game.submitQuote("zeta", 101.0, 99.0, 5);
    game.submitQuote("alpha", 99.0, 101.0, 5);
    expectEqual(game.tick(100.0), true, "leaderboard/crossed", failures);
    expectNear(game.playerPnL("zeta", 100.0), 0.0,
               "leaderboard/crossed-round-trip", failures);
    expectEqual(game.leaderboard(100.0),
                 std::vector<std::string>({"alpha", "zeta"}),
                 "leaderboard/tie-order", failures);
}

}  // namespace

int main() {
    int failures = 0;
    basicTrading(failures);
    validationAndLimits(failures);
    leaderboardAndCrossedQuote(failures);

    if (failures == 0) {
        std::cout << "\nAll public tests passed. Add your own edge cases.\n";
        return 0;
    }
    std::cout << "\n" << failures << " public test(s) failed.\n";
    return 1;
}
