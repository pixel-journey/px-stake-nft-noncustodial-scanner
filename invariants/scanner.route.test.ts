import { describe, it } from "node:test";
import assert from "node:assert/strict";
import { registerStake, stakeRoute } from "./scanner.ts";

describe("stakeRoute", () => {
  it("claims while alice still owns the asset and settles after it moves", () => {
    const row = registerStake(7n, "alice", 5n);
    assert.equal(stakeRoute(row, { assetId: 7n, owner: "alice" }), "claim");
    assert.equal(stakeRoute(row, { assetId: 7n, owner: "bob" }), "settle");
  });
});
