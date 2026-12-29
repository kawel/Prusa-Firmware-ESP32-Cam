/**
   @file connect_types.h

   @brief Here are defined types for communication with prusa connect backend

   @author Miroslav Pivovarsky
   Contact: miroslav.pivovarsky@gmail.com

   @bug: no know bug
*/

#pragma once

/**
 * @brief BackendAvailabilitStatus enum
 * status of backend availability
 */
enum BackendAvailabilitStatus {
  WaitForFirstConnection = 0,     ///< waiting for first connection to backend
  BackendAvailable = 1,           ///< backend is available
  BackendUnavailable = 2,         ///< backend is unavailable
};

/**
 * @brief BackendTransferResult enum
 * result of the last upload of a photo or the last sending of the device information to the backend
 */
enum BackendTransferResult {
  BackendTransferNone = 0,        ///< nothing sent to backend yet
  BackendTransferOk = 1,          ///< last upload or info was OK
  BackendTransferFailed = 2,      ///< last upload or info failed
  BackendTransferNoToken = 3,     ///< token is not set, nothing sent
};

/**
 * @brief SendDataToBackendType enum
 * type of data to send to backend
 */
enum SendDataToBackendType {
  SendPhoto = 0,                  ///< send photo to backend
  SendInfo = 1,                   ///< send device information to backend
};