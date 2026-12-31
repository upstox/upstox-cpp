# upstox_client::model::BatchExecutionSummary

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**total** | `getTotal()` | int32_t | The total number of order lines present in the payload.
**success** | `getSuccess()` | int32_t | The number of order lines that were successfully placed without any errors.
**error** | `getError()` | int32_t | The number of order lines that encountered errors during processing, despite their payloads being valid.

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
