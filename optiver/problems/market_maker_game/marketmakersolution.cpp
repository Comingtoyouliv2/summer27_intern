#include <algorithm>
#include <cmath>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class MarketMakerGame {
public:
    using Name = std::string;
    using Ranking = std::vector<std::pair<Name, double>>;

    explicit MarketMakerGame(double startingCash = 1000.0)
        : startingCash_(startingCash) {}

    bool addPlayer(const Name& name) {
        if (name.empty() || !std::isfinite(startingCash_) || startingCash_ < 0.0) {
            return false;
        }

        if (portfolios_.find(name) != portfolios_.end()) {
            return false;
        }

        portfolios_.emplace(name, Portfolio{startingCash_, 0.0});
        return true;
    }

    bool submitQuote(const Name& name,
                     double bid,
                     double ask,
                     double size) {
        if (portfolios_.find(name) == portfolios_.end()) {
            return false;
        }

        if (!validPrice(bid) || !validPrice(ask) || !validSize(size)) {
            return false;
        }

        pendingQuotes_[name] = Quote{bid, ask, size};
        return true;
    }

    bool runRound(double midPrice) {
        if (!validPrice(midPrice)) {
            return false;
        }

        for (const auto& [name, quote] : pendingQuotes_) {
            auto portfolioIt = portfolios_.find(name);
            if (portfolioIt == portfolios_.end()) {
                return false;
            }

            Portfolio& portfolio = portfolioIt->second;

            // The buy leg is always processed before the sell leg.
            if (quote.bid >= midPrice) {
                executeBuy(portfolio, midPrice, quote.size);
            }

            if (quote.ask <= midPrice) {
                executeSell(portfolio, midPrice, quote.size);
            }
        }

        pendingQuotes_.clear();
        return true;
    }

    std::optional<double> playerPnL(const Name& name,
                                    double markPrice) const {
        if (!validPrice(markPrice)) {
            return std::nullopt;
        }

        auto it = portfolios_.find(name);
        if (it == portfolios_.end()) {
            return std::nullopt;
        }

        const Portfolio& portfolio = it->second;
        const double pnl = portfolio.cash +
                           portfolio.inventory * markPrice -
                           startingCash_;

        if (!std::isfinite(pnl)) {
            return std::nullopt;
        }

        return pnl;
    }

    Ranking leaderboard(double markPrice) const {
        if (!validPrice(markPrice)) {
            return {};
        }

        Ranking scored;
        scored.reserve(portfolios_.size());

        for (const auto& [name, portfolio] : portfolios_) {
            const double pnl = portfolio.cash +
                               portfolio.inventory * markPrice -
                               startingCash_;

            if (std::isfinite(pnl)) {
                scored.emplace_back(name, pnl);
            }
        }

        std::sort(scored.begin(), scored.end(),
                  [](const auto& a, const auto& b) {
                      if (a.second != b.second) {
                          return a.second > b.second;
                      }

                      return a.first < b.first;
                  });

        return scored;
    }

private:
    struct Portfolio {
        double cash;
        double inventory;
    };

    struct Quote {
        double bid;
        double ask;
        double size;
    };

    double startingCash_;
    std::unordered_map<Name, Portfolio> portfolios_;
    std::unordered_map<Name, Quote> pendingQuotes_;

    static bool validPrice(double value) {
        return std::isfinite(value) && value >= 0.0;
    }

    static bool validSize(double value) {
        return std::isfinite(value) && value > 0.0;
    }

    static void executeBuy(Portfolio& portfolio,
                           double price,
                           double size) {
        if (!validPrice(price) || !validSize(size)) {
            return;
        }

        const double cost = price * size;
        if (!std::isfinite(cost) || portfolio.cash < cost) {
            return;
        }

        portfolio.cash -= cost;
        portfolio.inventory += size;
    }

    static void executeSell(Portfolio& portfolio,
                            double price,
                            double size) {
        if (!validPrice(price) || !validSize(size)) {
            return;
        }

        const double proceeds = price * size;
        if (!std::isfinite(proceeds) || portfolio.inventory < size) {
            return;
        }

        portfolio.inventory -= size;
        portfolio.cash += proceeds;
    }
};

