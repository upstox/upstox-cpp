# upstox_client::model::OAuthClientException

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**cause** | `getCause()` | std::shared_ptr&lt;[OAuthClientException_cause](OAuthClientException_cause.md)&gt; | 
**stackTrace** | `getStackTrace()` | std::vector&lt;std::shared_ptr&lt;[OAuthClientException_cause_stackTrace_inner](OAuthClientException_cause_stackTrace_inner.md)&gt;&gt; | 
**message** | `getMessage()` | utility::string_t | 
**suppressed** | `getSuppressed()` | std::vector&lt;std::shared_ptr&lt;[OAuthClientException_cause](OAuthClientException_cause.md)&gt;&gt; | 
**localizedMessage** | `getLocalizedMessage()` | utility::string_t | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
