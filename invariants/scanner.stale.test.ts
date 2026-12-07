import { describe, it } from "node:test";
import assert from "node:assert/strict";
import { isStale, registerStake, stakeRoute } from "./scanner.ts";

describe("isStale", () => {
  it("is false when owner matches and true after transfer", () => {
    const row = registerStake(1n, "alice", 10n);
    assert.equal(isStale(row, { assetId: 1n, owner: "alice" }), false);
    assert.equal(stakeRoute(row, { assetId: 1n, owner: "alice" }), "claim");
    assert.equal(isStale(row, { assetId: 1n, owner: "bob" }), true);
    assert.equal(stakeRoute(row, { assetId: 1n, owner: "bob" }), "settle");
  });
});
