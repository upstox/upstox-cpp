# upstox_client::model::IpoBidRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**quantity** | `getQuantity()` | int32_t | Number of shares bid for. Must be a multiple of the IPO's `lot_size` and at least its `minimum_quantity`
**price** | `getPrice()` | double | Bid price per share, in whole rupees — decimals are not accepted. Must sit within the IPO's price band, or equal its `cut_off_price`

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
