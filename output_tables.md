# Smart Grid Simulation Output Tables

## Table 1: Detailed Timings for 5 Smart Meters per Fog Node (ms)

| Fog Node | Encryption (ms)<br/><sub><code>enc = total_enc / (cycles × meters)</code></sub> | Auth Tag (ms)<br/><sub><code>tag = total_tag / (cycles × meters)</code></sub> | Auth Verification (ms)<br/><sub><code>authv = total_authv / (cycles × pkts)</code></sub> | Aggregation (ms)<br/><sub><code>agg = total_agg / cycles</code></sub> |
|:--------:|:----------------:|:--------------:|:---------------------:|:----------------:|
| 1 | <b>117.928</b> | <b>0.002</b> | <b>48.281</b> | <b>4.222</b> |
| 2 | <b>116.735</b> | <b>0.002</b> | <b>48.137</b> | <b>4.104</b> |
| 3 | <b>120.802</b> | <b>0.002</b> | <b>48.302</b> | <b>4.237</b> |
| 4 | <b>120.211</b> | <b>0.001</b> | <b>48.659</b> | <b>4.259</b> |
| 5 | <b>120.598</b> | <b>0.003</b> | <b>50.320</b> | <b>4.104</b> |
| 6 | <b>118.557</b> | <b>0.002</b> | <b>48.276</b> | <b>4.166</b> |

| Control Center | Auth (all fogs, ms)<br/><sub><code>cc_auth = total_cc_auth / cycles</code></sub> | Aggregation (ms)<br/><sub><code>cc_agg = total_cc_agg / cycles</code></sub> | Decryption (ms)<br/><sub><code>cc_dec = total_cc_dec / cycles</code></sub> |
|:-------------:|:-------------------:|:----------------:|:---------------:|
| CC | <b>7.892</b> | <b>0.019</b> | <b>89.370</b> |

---

## Table 2: Timings for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
|:------------:|:----------------------------------:|:--------------------------------:|:--------------------------------------:|
| 10 | <b>113.871</b> | <b>0.001</b> | <b>495.180</b> |
| 20 | <b>223.919</b> | <b>0.003</b> | <b>962.476</b> |
| 30 | <b>328.581</b> | <b>0.004</b> | <b>1513.389</b> |
| 40 | <b>415.905</b> | <b>0.006</b> | <b>1926.751</b> |
| 50 | <b>567.378</b> | <b>0.008</b> | <b>2388.057</b> |

---

## Table 3: Computation and Cryptography Time for 100, 200, 300, 400, 500 Operations (ms)

| Operations | Encryption (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> | Aggregation (ms)<br/><sub><code>agg = N × avg_agg</code></sub> | Decryption (ms)<br/><sub><code>dec = N × avg_dec</code></sub> |
|:----------:|:----------------------------------:|:-------------------------------:|:--------------------------------------:|:-----------------------------------:|:-----------------------------------:|
| 100 | <b>1039.949</b> | <b>0.014</b> | <b>4809.092</b> | <b>397.559</b> | <b>101.036</b> |
| 200 | <b>2207.117</b> | <b>0.029</b> | <b>9535.071</b> | <b>856.158</b> | <b>193.034</b> |
| 300 | <b>3372.737</b> | <b>0.045</b> | <b>14075.703</b> | <b>1251.920</b> | <b>283.444</b> |
| 400 | <b>4420.100</b> | <b>0.059</b> | <b>18783.897</b> | <b>1617.480</b> | <b>377.776</b> |
| 500 | <b>5541.317</b> | <b>0.077</b> | <b>23434.134</b> | <b>2034.679</b> | <b>480.513</b> |

---

## Table 4: End-to-End and Transmission Breakdown for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Meter→Fog Comm (ms)<br/><sub><code>comm1 = (tot_m2f × N) / tot_meters</code></sub> | Fog→CC Comm (ms)<br/><sub><code>comm2 = (tot_f2cc × N) / tot_meters</code></sub> | Total Time (ms)<br/><sub><code>total = comm1 + comm2 + enc + tag + agg + dec + cc_auth + cc_agg</code></sub> |
|:------------:|:-----------------------------------------------------:|:-----------------------------------------------:|:---------------------------------------------------------------:|
| 10 | <b>0.082</b> | <b>0.006</b> | <b>3321.742</b> |
| 20 | <b>0.164</b> | <b>0.012</b> | <b>3321.829</b> |
| 30 | <b>0.245</b> | <b>0.017</b> | <b>3321.917</b> |
| 40 | <b>0.327</b> | <b>0.023</b> | <b>3322.004</b> |
| 50 | <b>0.409</b> | <b>0.029</b> | <b>3322.092</b> |

---
