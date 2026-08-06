#include <optional>
#include <string>
#include <utility>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include <cmath>
#include <algorithm>

class MarketMakerGame {
public:
    using Name = std::string;
    using Ranking = std::vector<std::pair<Name, double>>;

    explicit MarketMakerGame(double startingCash = 1000.0) : startingCash_{startingCash} {};

    bool addPlayer(const Name& name) {
        if (isDuplicatedName(name)) {throw std::invalid_argument("name is already registered");}  
        if (isEmptyName(name)) {throw std::invalid_argument("name cannot be emtpy");}

        userPortfolio_[name].cash = startingCash_;
        userPortfolio_[name].inventory = 0.0;
        return true; 
    }

    bool submitQuote(const Name& name, double bid, double ask, double size) {
        if (isDuplicatedName(name)) {throw std::invalid_argument("name is already registered");}  
        if (isEmptyName(name)) {throw std::invalid_argument("name cannot be emtpy");}

        if (!validPriceAndSize(bid) || !validPriceAndSize(ask) || !validPriceAndSize(size)) return false;

        pendingQuote_[name] = Quote{bid, ask, size}; // remember this way of bundling values

        return true;
    }

    // This is what actually executes the trades.
    bool runRound(double midPrice) {
        if (!validPriceOnly(midPrice)) return false;

        for(auto& [name, quote] : pendingQuote_) {
            // Without a quote there is no-op
            userPortfolio& pf = userPortfolio_[name];

            if (pendingQuote_[name].buyPrice == 0.0 || pendingQuote_[name].sellPrice == 0.0) {
                return false; 
            }

            if (pendingQuote_[name].buyPrice >= midPrice) {
                executeBuy(pf, midPrice, quote.size);
            }

            if (pendingQuote_[name].sellPrice <= midPrice) {
                executeBuy(pf, midPrice, quote.size);
            }
        }

        priceHistory_.push_back(midPrice);
        pendingQuote_.clear();

        return true;
    }

    //PnL = cash + inventory * markPrice - startingCash 
    std::optional<double> playerPnL(const Name& name, double markPrice) const {
        // Since this is std::optional<double> type return std::nullopt is required
        if (userPortfolio_.find(name) == userPortfolio_.end()) return std::nullopt;
        if (name.size() == 0) return std::nullopt;

        if (!validPriceOnly(markPrice)) return std::nullopt;

        // Where I stopped ---- review! 
        auto it = userPortfolio_.find(name);

        if(it == userPortfolio_.end()) {
            return std::nullopt;
        }

        const userPortfolio& portfolio = it->second;

        return portfolio.cash + (portfolio.inventory * markPrice) - startingCash_;
    }

    //using Ranking = std::vector<std::pair<Name, double>>;
    // std::vector<double> priceHistory_; 
    /*
        At a supplied `mark price`, calculate PnL for every player and return the ranking.
        - Sort by descending PnL.
        - Break equal-PnL ties by ascending player name.
        - Do not include unknown players.
        - Never let `unordered_map` iteration order determine the result.
    */
    Ranking leaderboard(double markPrice) const {
        if(!validPriceOnly(markPrice)) return {};

        std::vector<std::pair<Name, double>> scored; 
        scored.reserve(userPortfolio_.size());

        // The score goes into `scored` together with the name.
        for(auto& [name, pf] : userPortfolio_) {
            scored.emplace_back(name, playerPnL(name, markPrice));
        }

        // Sort Descending order 
        std::sort(scored.begin(), scored.end(), 
            [](const auto& a, const auto& b) {
                if (a.second != b.second) return a.second > b.second;
                return a.first < b.first; // lexicographical
            });


        return scored;
    }

private:
    struct Quote {
        double buyPrice = 0.0;
        double sellPrice = 0.0;
        double size = 0.0;
    };

    struct userPortfolio {
        double cash = 0.0;
        double inventory = 0.0;
    };

    double startingCash_;

    std::unordered_map<Name, userPortfolio> userPortfolio_;
    std::unordered_map<Name, Quote> pendingQuote_;
    std::vector<double> priceHistory_;
    
    bool isDuplicatedName(const Name& name) {
        return userPortfolio_.find(name) != userPortfolio_.end(); // must exist to be able to trade
    }

    bool isEmptyName(const Name& name) {
        return name.size() == 0;
    }

    static bool validPriceOnly(double price) {
        return std::isfinite(price) && price > 0.0;
    }

    // price can be sellPrice or buyPrice
    static bool validPriceAndSize(double priceOrSize) {
        return std::isfinite(priceOrSize) && priceOrSize > 0;
    }

    // From here on is the part that directly touches the user's portfolio.
    static void executeSell(userPortfolio& pf, double price, double size) {
        if (!validPriceOnly(price) || size < 0.0) return;

        const double totalCost = price * size;

        if (!validPriceOnly(totalCost) || pf.inventory < size) {
            return;
        }

        pf.cash += totalCost;
        pf.inventory -= size;
    }

    static void executeBuy(userPortfolio& pf, double price, double size) {
        if (!validPriceOnly(price) || size < 0.0) return;

        const double totalCost = price * size;

        if (!validPriceOnly(totalCost) || pf.cash < totalCost) {
            return;
        }
        pf.inventory += size;
        pf.cash -= totalCost;
    }


    
};

