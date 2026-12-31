# upstox_client::model::IpoOrderBid

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**quantity** | `getQuantity()` | int32_t | Number of shares bid for
**price** | `getPrice()` | double | Bid price per share
**amount** | `getAmount()` | double | Value of the bid, quantity x price
**message** | `getMessage()` | utility::string_t | Message from the exchange for this bid, when one was returned

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
