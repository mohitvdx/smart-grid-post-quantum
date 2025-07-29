# Smart Grid Simulation Output Tables

## Table 1: Detailed Timings for 5 Smart Meters per Fog Node (ms)

| Fog Node | Encryption (ms)<br/><sub><code>enc = total_enc / (cycles × meters)</code></sub> | Auth Tag (ms)<br/><sub><code>tag = total_tag / (cycles × meters)</code></sub> | Auth Verification (ms)<br/><sub><code>authv = total_authv / (cycles × pkts)</code></sub> | Aggregation (ms)<br/><sub><code>agg = total_agg / cycles</code></sub> |
|:--------:|:----------------:|:--------------:|:---------------------:|:----------------:|
| 1 | <b>110.208</b> | <b>0.002</b> | <b>30.571</b> | <b>4.237</b> |
| 2 | <b>98.350</b> | <b>0.002</b> | <b>32.062</b> | <b>2.529</b> |
| 3 | <b>93.570</b> | <b>0.002</b> | <b>30.507</b> | <b>4.208</b> |
| 4 | <b>96.987</b> | <b>0.001</b> | <b>30.487</b> | <b>3.974</b> |
| 5 | <b>96.872</b> | <b>0.003</b> | <b>30.864</b> | <b>4.197</b> |
| 6 | <b>97.290</b> | <b>0.002</b> | <b>31.012</b> | <b>2.633</b> |

| Control Center | Auth (all fogs, ms)<br/><sub><code>cc_auth = total_cc_auth / cycles</code></sub> | Aggregation (ms)<br/><sub><code>cc_agg = total_cc_agg / cycles</code></sub> | Decryption (ms)<br/><sub><code>cc_dec = total_cc_dec / cycles</code></sub> |
|:-------------:|:-------------------:|:----------------:|:---------------:|
| CC | <b>7.653</b> | <b>0.008</b> | <b>0.011</b> |

---

## Table 2: Timings for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
|:------------:|:----------------------------------:|:--------------------------------:|:--------------------------------------:|
| 10 | <b>95.860</b> | <b>0.001</b> | <b>321.681</b> |
| 20 | <b>198.575</b> | <b>0.002</b> | <b>608.566</b> |
| 30 | <b>279.254</b> | <b>0.004</b> | <b>955.487</b> |
| 40 | <b>380.986</b> | <b>0.005</b> | <b>1295.479</b> |
| 50 | <b>496.875</b> | <b>0.006</b> | <b>1506.129</b> |

---

## Table 3: Computation and Cryptography Time for 100, 200, 300, 400, 500 Operations (ms)

| Operations | Encryption (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> | Aggregation (ms)<br/><sub><code>agg = N × avg_agg</code></sub> | Decryption (ms)<br/><sub><code>dec = N × avg_dec</code></sub> |
|:----------:|:----------------------------------:|:-------------------------------:|:--------------------------------------:|:-----------------------------------:|:-----------------------------------:|
| 100 | <b>938.000</b> | <b>0.012</b> | <b>2955.509</b> | <b>356.830</b> | <b>0.012</b> |
| 200 | <b>1833.093</b> | <b>0.024</b> | <b>6061.665</b> | <b>693.705</b> | <b>0.026</b> |
| 300 | <b>2793.135</b> | <b>0.037</b> | <b>9598.083</b> | <b>1089.568</b> | <b>0.039</b> |
| 400 | <b>3880.198</b> | <b>0.051</b> | <b>12036.459</b> | <b>1443.231</b> | <b>0.053</b> |
| 500 | <b>4957.968</b> | <b>0.063</b> | <b>15986.622</b> | <b>1867.953</b> | <b>0.061</b> |

---

## Table 4: End-to-End and Transmission Breakdown for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Meter→Fog Comm (ms)<br/><sub><code>comm1 = (tot_m2f × N) / tot_meters</code></sub> | Fog→CC Comm (ms)<br/><sub><code>comm2 = (tot_f2cc × N) / tot_meters</code></sub> | Total Time (ms)<br/><sub><code>total = comm1 + comm2 + enc + tag + agg + dec + cc_auth + cc_agg</code></sub> |
|:------------:|:-----------------------------------------------------:|:-----------------------------------------------:|:---------------------------------------------------------------:|
| 10 | <b>0.080</b> | <b>0.004</b> | <b>2678.299</b> |
| 20 | <b>0.160</b> | <b>0.008</b> | <b>2678.383</b> |
| 30 | <b>0.240</b> | <b>0.012</b> | <b>2678.467</b> |
| 40 | <b>0.320</b> | <b>0.016</b> | <b>2678.551</b> |
| 50 | <b>0.400</b> | <b>0.021</b> | <b>2678.636</b> |

---
