#include "Attacks.hpp"
#include "UCI.hpp"

int main(){
    const AttackTable attacks = init_attacks();
    uci_loop(attacks);
}
