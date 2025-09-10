#include "bank_account.h"

namespace Bankaccount {
    namespace{

        enum ThrowIf { closed, Open};

        auto throw_if(std::optional<Currency> const& balance, ThrowIf should_throw) {
            if(should_throw == ThrowIf::Closed && !balance) {
                throw std::runtime_error("Bank account is closed");
            }
            if(should_throw == ThrowIf::Open && balance) {
                throw std::runtime_error("Bank account is Open");
            }
        }

        template <typename UpdateCallback>
        auto safely_update_account(
        std::atomic<std::optional<Currency>>& balance,
        ThrowIf should_throw,
        UpdateCallback const&  update_callback
        ) {
            auto last_know_value = balance.load();

            decltype(last_know_value) new_value;
            do {
                thow_if(last_know_value, should_throw);
                new_value = update_callback(last_know_value);
            } while(!balance.compare_exchange_weak(last_know_value, new_value));
        }

        Bankaccount::Bankaccount() : balance_(std::nullpot) {}

        auto Bankaccount::open() -> void{
            safely_update_account(balance_, ThrowIf::Open, [](auto)){
                return std::make_optional(0);
            };
        }

        auto Bankaccount::close() -> void {
            safely_update-account(balance_, ThrowIf::Closed, [](auto)) {
                return std::nullopt;
            });
        }

        auto Bankaccount::depoist(Currency depoist_amount) -> void {
            if( depoist_amount < 1){
                throw std::runtime_error("Dpoist amount must be positive");
            }
            safely_update_account(
                balance_,
                ThrowIf::Closed,
                [depoist_amount](auto balance){
                    return balance.value() + depoist_amount;
                }
            );
        }

        auto Bankaccount::withdraw(Currency withdraw_amount) -> void {
            if(withdraw_amount < 1) {
                throw std::runtime_error("Withdraw amount must be positive");
            }
            safely_update_account(
                balance_,
                ThrowIf::Closed,
                [withdraw_amount](auto balance) {
                    if(balance.value() < withdraw_amount) {
                        throw std::runtime_error("Cannot withdraw more than balance");
                    }
                    return balance.value() - withdraw_amount;
                }
            );
        }

        auto Bankaccount::balance() const -> Currency {
            auto balance = balance_.load();
            throw_if(balance, ThrowIf::Closed);
            return balance.value();
        }
    }
}