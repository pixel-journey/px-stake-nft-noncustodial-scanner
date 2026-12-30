#include <eosio/asset.hpp>
#include <eosio/eosio.hpp>
#include <eosio/system.hpp>
#include <string>
#include <vector>

using namespace eosio;

/**
 * Educational Non-Custodial NFT Staking Scanner contract for WAX / Antelope.
 *
 * Teaches:
 * - Registering a stake pointer WITHOUT moving the NFT out of the owner's wallet
 * - Re-verifying live ownership directly against atomicassets::assets (scoped by owner) on every claim()
 * - Trade-off: because the NFT stays in the user's wallet, they can transfer or sell it mid-stake;
 *   if ownership changed, claim() refuses and settle() clears the stale pointer with 0 reward
 * - User-paid RAM on register() and RAM reclamation on unstake() / settle()
 *
 * Educational example — not deployed on mainnet and not audited.
 */
CONTRACT px_noncustodial_stake : public contract {
public:
    using contract::contract;

    struct aa_asset_row {
        uint64_t asset_id;
        name collection_name;
        name schema_name;
        int32_t template_id;
        name ram_payer;
        std::vector<asset> backed_tokens;
        std::vector<uint8_t> immutable_serialized_data;
        std::vector<uint8_t> mutable_serialized_data;

        uint64_t primary_key() const { return asset_id; }
    };
    using aa_assets_table = multi_index<"assets"_n, aa_asset_row>;

    struct [[eosio::table]] stake_ptr {
        uint64_t asset_id = 0;
        name owner;
        name collection_name;
        uint64_t rate_per_sec = 1;
        uint32_t last_claim_sec = 0;
        uint64_t total_claimed = 0;

        uint64_t primary_key() const { return asset_id; }
        uint64_t by_owner() const { return owner.value; }
    };

    using stakes_table = multi_index<
        "stakes"_n,
        stake_ptr,
        indexed_by<"byowner"_n, const_mem_fun<stake_ptr, uint64_t, &stake_ptr::by_owner>>
    >;

    // Register an NFT non-custodially: owner pays RAM and keeps the NFT in their own wallet.
    [[eosio::action]]
    void registerasset(const name& owner, uint64_t asset_id, const name& expected_collection) {
        require_auth(owner);
        check(still_owns(owner, asset_id, expected_collection), "owner does not currently hold asset in expected collection");

        stakes_table stakes(get_self(), get_self().value);
        check(stakes.find(asset_id) == stakes.end(), "asset already registered");

        const uint32_t now = current_time_point().sec_since_epoch();
        stakes.emplace(owner, [&](auto& s) {
            s.asset_id = asset_id;
            s.owner = owner;
            s.collection_name = expected_collection;
            s.rate_per_sec = 1;
            s.last_claim_sec = now;
            s.total_claimed = 0;
        });
    }

    // Claim accrued points ONLY if live AtomicAssets ownership still matches the registered owner.
    [[eosio::action]]
    uint64_t claim(uint64_t asset_id) {
        stakes_table stakes(get_self(), get_self().value);
        auto it = stakes.find(asset_id);
        check(it != stakes.end(), "stake pointer not found");
        require_auth(it->owner);

        // Critical non-custodial check: re-verify live ownership at claim time!
        check(still_owns(it->owner, asset_id, it->collection_name), "NFT left owner wallet; call settle to clear stale row");

        const uint32_t now = current_time_point().sec_since_epoch();
        check(now > it->last_claim_sec, "nothing accrued yet");
        const uint64_t elapsed = static_cast<uint64_t>(now - it->last_claim_sec);
        const uint64_t reward = elapsed * it->rate_per_sec;

        stakes.modify(it, same_payer, [&](auto& s) {
            s.last_claim_sec = now;
            s.total_claimed += reward;
        });
        return reward;
    }

    // Permissionless stale-row cleanup: if the NFT left the registered owner's wallet,
    // anyone (including the new buyer) can clear the stale row with 0 reward and reclaim RAM.
    [[eosio::action]]
    void settle(uint64_t asset_id) {
        stakes_table stakes(get_self(), get_self().value);
        auto it = stakes.find(asset_id);
        check(it != stakes.end(), "stake pointer not found");
        check(!still_owns(it->owner, asset_id, it->collection_name), "owner still holds NFT; cannot force-settle");
        stakes.erase(it);
    }

    [[eosio::action]]
    void unstake(uint64_t asset_id) {
        stakes_table stakes(get_self(), get_self().value);
        auto it = stakes.find(asset_id);
        check(it != stakes.end(), "stake pointer not found");
        require_auth(it->owner);
        stakes.erase(it);
    }

private:
    static bool still_owns(const name& owner, uint64_t asset_id, const name& expected_collection) {
        aa_assets_table aa("atomicassets"_n, owner.value);
        auto ait = aa.find(asset_id);
        return ait != aa.end() && ait->collection_name == expected_collection;
    }
};
