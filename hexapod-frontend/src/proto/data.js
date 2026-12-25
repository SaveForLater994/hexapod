/*eslint-disable block-scoped-var, id-length, no-control-regex, no-magic-numbers, no-mixed-operators, no-prototype-builtins, no-redeclare, no-shadow, no-var, sort-vars, default-case, jsdoc/require-param*/
import $protobuf from "protobufjs/minimal.js";

// Common aliases
const $Reader = $protobuf.Reader, $Writer = $protobuf.Writer, $util = $protobuf.util;
const $Object = $util.global.Object, $undefined = $util.global.undefined, $Error = $util.global.Error, $RangeError = $util.global.RangeError, $TypeError = $util.global.TypeError, $Number = $util.global.Number, $isFinite = $util.global.isFinite, $String = $util.global.String, $Boolean = $util.global.Boolean;

// Exported root namespace
const $root = $protobuf.roots["default"] || ($protobuf.roots["default"] = {});

export const robot = $root.robot = (() => {

    /**
     * Namespace robot.
     * @exports robot
     * @namespace
     */
    const robot = {};

    robot.data = (function() {

        /**
         * Namespace data.
         * @memberof robot
         * @namespace
         */
        const data = {};

        data.Vector = (function() {

            /**
             * Properties of a Vector.
             * @typedef {Object} robot.data.Vector.$Properties
             * @property {number|null} [X] Vector X
             * @property {number|null} [Y] Vector Y
             * @property {number|null} [Z] Vector Z
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */

            /**
             * Properties of a Vector.
             * @memberof robot.data
             * @interface IVector
             * @augments robot.data.Vector.$Properties
             * @deprecated Use robot.data.Vector.$Properties instead.
             */

            /**
             * Shape of a Vector.
             * @typedef {robot.data.Vector.$Properties} robot.data.Vector.$Shape
             */

            /**
             * Constructs a new Vector.
             * @memberof robot.data
             * @classdesc Represents a Vector.
             * @constructor
             * @param {robot.data.Vector.$Properties=} [properties] Properties to set
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */
            const Vector = function (properties) {
                if (properties)
                    for (let keys = $Object.keys(properties), i = 0; i < keys.length; ++i)
                        if (properties[keys[i]] != null && keys[i] !== "__proto__")
                            this[keys[i]] = properties[keys[i]];
            };

            /**
             * Vector X.
             * @member {number} X
             * @memberof robot.data.Vector
             * @instance
             */
            Vector.prototype.X = 0;

            /**
             * Vector Y.
             * @member {number} Y
             * @memberof robot.data.Vector
             * @instance
             */
            Vector.prototype.Y = 0;

            /**
             * Vector Z.
             * @member {number} Z
             * @memberof robot.data.Vector
             * @instance
             */
            Vector.prototype.Z = 0;

            /**
             * Creates a new Vector instance using the specified properties.
             * @function create
             * @memberof robot.data.Vector
             * @static
             * @param {robot.data.Vector.$Properties=} [properties] Properties to set
             * @returns {robot.data.Vector} Vector instance
             * @type {{
             *   (properties: robot.data.Vector.$Shape): robot.data.Vector & robot.data.Vector.$Shape;
             *   (properties?: robot.data.Vector.$Properties): robot.data.Vector;
             * }}
             */
            Vector.create = function(properties) {
                return new Vector(properties);
            };

            /**
             * Encodes the specified Vector message. Does not implicitly {@link robot.data.Vector.verify|verify} messages.
             * @function encode
             * @memberof robot.data.Vector
             * @static
             * @param {robot.data.Vector.$Properties} message Vector message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Vector.encode = function (message, writer, _depth) {
                if (!writer)
                    writer = $Writer.create();
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                if (message.X != null && $Object.hasOwnProperty.call(message, "X") && !$Object.is(message.X, 0))
                    writer.uint32(/* id 1, wireType 5 =*/13).float(message.X);
                if (message.Y != null && $Object.hasOwnProperty.call(message, "Y") && !$Object.is(message.Y, 0))
                    writer.uint32(/* id 2, wireType 5 =*/21).float(message.Y);
                if (message.Z != null && $Object.hasOwnProperty.call(message, "Z") && !$Object.is(message.Z, 0))
                    writer.uint32(/* id 3, wireType 5 =*/29).float(message.Z);
                if (message.$unknowns != null && $Object.hasOwnProperty.call(message, "$unknowns"))
                    for (let i = 0; i < message.$unknowns.length; ++i)
                        writer.raw(message.$unknowns[i]);
                return writer;
            };

            /**
             * Encodes the specified Vector message, length delimited. Does not implicitly {@link robot.data.Vector.verify|verify} messages.
             * @function encodeDelimited
             * @memberof robot.data.Vector
             * @static
             * @param {robot.data.Vector.$Properties} message Vector message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Vector.encodeDelimited = function(message, writer) {
                return this.encode(message, (writer || $Writer.create()).fork()).ldelim();
            };

            /**
             * Decodes a Vector message from the specified reader or buffer.
             * @function decode
             * @memberof robot.data.Vector
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @param {number} [length] Message length if known beforehand
             * @returns {robot.data.Vector & robot.data.Vector.$Shape} Vector
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Vector.decode = function (reader, length, _end, _depth, _target) {
                if (!(reader instanceof $Reader))
                    reader = $Reader.create(reader);
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $Reader.recursionLimit)
                    throw $Error("max depth exceeded");
                let end, message, value;
                if (length === $undefined)
                    end = reader.len;
                else {
                    end = reader.pos + length;
                    if (end > reader.len)
                        throw $RangeError("index out of range");
                    length = reader.len;
                    reader.len = end;
                }
                message = _target || new $root.robot.data.Vector();
                while (reader.pos < end) {
                    let start = reader.pos;
                    let tag = reader.tag();
                    if (tag === _end) {
                        _end = $undefined;
                        break;
                    }
                    let wireType = tag & 7;
                    switch (tag >>>= 3) {
                    case 1: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.X = value;
                            else
                                delete message.X;
                            continue;
                        }
                    case 2: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.Y = value;
                            else
                                delete message.Y;
                            continue;
                        }
                    case 3: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.Z = value;
                            else
                                delete message.Z;
                            continue;
                        }
                    }
                    reader.skipType(wireType, _depth, tag);
                    if (!reader.discardUnknown) {
                        $util.makeProp(message, "$unknowns", false);
                        (message.$unknowns || (message.$unknowns = [])).push(reader.raw(start, reader.pos));
                    }
                }
                if (length !== $undefined) {
                    if (reader.pos !== end)
                        throw $RangeError("index out of range");
                    reader.len = length;
                }
                if (_end !== $undefined)
                    throw $Error("missing end group");
                return message;
            };

            /**
             * Decodes a Vector message from the specified reader or buffer, length delimited.
             * @function decodeDelimited
             * @memberof robot.data.Vector
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @returns {robot.data.Vector & robot.data.Vector.$Shape} Vector
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Vector.decodeDelimited = function(reader) {
                if (!(reader instanceof $Reader))
                    reader = new $Reader(reader);
                return this.decode(reader, reader.size());
            };

            /**
             * Verifies a Vector message.
             * @function verify
             * @memberof robot.data.Vector
             * @static
             * @param {Object.<string,*>} message Plain object to verify
             * @returns {string|null} `null` if valid, otherwise the reason why it is not
             */
            Vector.verify = function (message, _depth) {
                if (typeof message !== "object" || message === null)
                    return "object expected";
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    return "max depth exceeded";
                if (message.X != null && $Object.hasOwnProperty.call(message, "X"))
                    if (typeof message.X !== "number")
                        return "X: number expected";
                if (message.Y != null && $Object.hasOwnProperty.call(message, "Y"))
                    if (typeof message.Y !== "number")
                        return "Y: number expected";
                if (message.Z != null && $Object.hasOwnProperty.call(message, "Z"))
                    if (typeof message.Z !== "number")
                        return "Z: number expected";
                return null;
            };

            /**
             * Creates a Vector message from a plain object. Also converts values to their respective internal types.
             * @function fromObject
             * @memberof robot.data.Vector
             * @static
             * @param {Object.<string,*>} object Plain object
             * @returns {robot.data.Vector} Vector
             */
            Vector.fromObject = function (object, _depth) {
                if (object instanceof $root.robot.data.Vector)
                    return object;
                if (!$util.isObject(object))
                    throw $TypeError(".robot.data.Vector: object expected");
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let message = new $root.robot.data.Vector();
                if (object.X != null)
                    if (!$Object.is($Number(object.X), 0))
                        message.X = $Number(object.X);
                if (object.Y != null)
                    if (!$Object.is($Number(object.Y), 0))
                        message.Y = $Number(object.Y);
                if (object.Z != null)
                    if (!$Object.is($Number(object.Z), 0))
                        message.Z = $Number(object.Z);
                return message;
            };

            /**
             * Creates a plain object from a Vector message. Also converts values to other types if specified.
             * @function toObject
             * @memberof robot.data.Vector
             * @static
             * @param {robot.data.Vector} message Vector
             * @param {$protobuf.IConversionOptions} [options] Conversion options
             * @returns {Object.<string,*>} Plain object
             */
            Vector.toObject = function (message, options, _depth) {
                if (!options)
                    options = {};
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let object = {};
                if (options.defaults) {
                    object.X = 0;
                    object.Y = 0;
                    object.Z = 0;
                }
                if (message.X != null && $Object.hasOwnProperty.call(message, "X"))
                    object.X = options.json && !$isFinite(message.X) ? $String(message.X) : message.X;
                if (message.Y != null && $Object.hasOwnProperty.call(message, "Y"))
                    object.Y = options.json && !$isFinite(message.Y) ? $String(message.Y) : message.Y;
                if (message.Z != null && $Object.hasOwnProperty.call(message, "Z"))
                    object.Z = options.json && !$isFinite(message.Z) ? $String(message.Z) : message.Z;
                return object;
            };

            /**
             * Converts this Vector to JSON.
             * @function toJSON
             * @memberof robot.data.Vector
             * @instance
             * @returns {Object.<string,*>} JSON object
             */
            Vector.prototype.toJSON = function() {
                return Vector.toObject(this, $protobuf.util.toJSONOptions);
            };

            /**
             * Gets the type url for Vector
             * @function getTypeUrl
             * @memberof robot.data.Vector
             * @static
             * @param {string} [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns {string} The type url
             */
            Vector.getTypeUrl = function(prefix) {
                if (prefix === $undefined)
                    prefix = "type.googleapis.com";
                return prefix + "/robot.data.Vector";
            };

            return Vector;
        })();

        data.LegData = (function() {

            /**
             * Properties of a LegData.
             * @typedef {Object} robot.data.LegData.$Properties
             * @property {number|null} [coxaAngle] LegData coxaAngle
             * @property {number|null} [femurAngle] LegData femurAngle
             * @property {number|null} [tibiaAngle] LegData tibiaAngle
             * @property {boolean|null} [isWorking] LegData isWorking
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */

            /**
             * Properties of a LegData.
             * @memberof robot.data
             * @interface ILegData
             * @augments robot.data.LegData.$Properties
             * @deprecated Use robot.data.LegData.$Properties instead.
             */

            /**
             * Shape of a LegData.
             * @typedef {robot.data.LegData.$Properties} robot.data.LegData.$Shape
             */

            /**
             * Constructs a new LegData.
             * @memberof robot.data
             * @classdesc Represents a LegData.
             * @constructor
             * @param {robot.data.LegData.$Properties=} [properties] Properties to set
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */
            const LegData = function (properties) {
                if (properties)
                    for (let keys = $Object.keys(properties), i = 0; i < keys.length; ++i)
                        if (properties[keys[i]] != null && keys[i] !== "__proto__")
                            this[keys[i]] = properties[keys[i]];
            };

            /**
             * LegData coxaAngle.
             * @member {number} coxaAngle
             * @memberof robot.data.LegData
             * @instance
             */
            LegData.prototype.coxaAngle = 0;

            /**
             * LegData femurAngle.
             * @member {number} femurAngle
             * @memberof robot.data.LegData
             * @instance
             */
            LegData.prototype.femurAngle = 0;

            /**
             * LegData tibiaAngle.
             * @member {number} tibiaAngle
             * @memberof robot.data.LegData
             * @instance
             */
            LegData.prototype.tibiaAngle = 0;

            /**
             * LegData isWorking.
             * @member {boolean} isWorking
             * @memberof robot.data.LegData
             * @instance
             */
            LegData.prototype.isWorking = false;

            /**
             * Creates a new LegData instance using the specified properties.
             * @function create
             * @memberof robot.data.LegData
             * @static
             * @param {robot.data.LegData.$Properties=} [properties] Properties to set
             * @returns {robot.data.LegData} LegData instance
             * @type {{
             *   (properties: robot.data.LegData.$Shape): robot.data.LegData & robot.data.LegData.$Shape;
             *   (properties?: robot.data.LegData.$Properties): robot.data.LegData;
             * }}
             */
            LegData.create = function(properties) {
                return new LegData(properties);
            };

            /**
             * Encodes the specified LegData message. Does not implicitly {@link robot.data.LegData.verify|verify} messages.
             * @function encode
             * @memberof robot.data.LegData
             * @static
             * @param {robot.data.LegData.$Properties} message LegData message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            LegData.encode = function (message, writer, _depth) {
                if (!writer)
                    writer = $Writer.create();
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                if (message.coxaAngle != null && $Object.hasOwnProperty.call(message, "coxaAngle") && !$Object.is(message.coxaAngle, 0))
                    writer.uint32(/* id 1, wireType 5 =*/13).float(message.coxaAngle);
                if (message.femurAngle != null && $Object.hasOwnProperty.call(message, "femurAngle") && !$Object.is(message.femurAngle, 0))
                    writer.uint32(/* id 2, wireType 5 =*/21).float(message.femurAngle);
                if (message.tibiaAngle != null && $Object.hasOwnProperty.call(message, "tibiaAngle") && !$Object.is(message.tibiaAngle, 0))
                    writer.uint32(/* id 3, wireType 5 =*/29).float(message.tibiaAngle);
                if (message.isWorking != null && $Object.hasOwnProperty.call(message, "isWorking") && message.isWorking !== false)
                    writer.uint32(/* id 4, wireType 0 =*/32).bool(message.isWorking);
                if (message.$unknowns != null && $Object.hasOwnProperty.call(message, "$unknowns"))
                    for (let i = 0; i < message.$unknowns.length; ++i)
                        writer.raw(message.$unknowns[i]);
                return writer;
            };

            /**
             * Encodes the specified LegData message, length delimited. Does not implicitly {@link robot.data.LegData.verify|verify} messages.
             * @function encodeDelimited
             * @memberof robot.data.LegData
             * @static
             * @param {robot.data.LegData.$Properties} message LegData message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            LegData.encodeDelimited = function(message, writer) {
                return this.encode(message, (writer || $Writer.create()).fork()).ldelim();
            };

            /**
             * Decodes a LegData message from the specified reader or buffer.
             * @function decode
             * @memberof robot.data.LegData
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @param {number} [length] Message length if known beforehand
             * @returns {robot.data.LegData & robot.data.LegData.$Shape} LegData
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            LegData.decode = function (reader, length, _end, _depth, _target) {
                if (!(reader instanceof $Reader))
                    reader = $Reader.create(reader);
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $Reader.recursionLimit)
                    throw $Error("max depth exceeded");
                let end, message, value;
                if (length === $undefined)
                    end = reader.len;
                else {
                    end = reader.pos + length;
                    if (end > reader.len)
                        throw $RangeError("index out of range");
                    length = reader.len;
                    reader.len = end;
                }
                message = _target || new $root.robot.data.LegData();
                while (reader.pos < end) {
                    let start = reader.pos;
                    let tag = reader.tag();
                    if (tag === _end) {
                        _end = $undefined;
                        break;
                    }
                    let wireType = tag & 7;
                    switch (tag >>>= 3) {
                    case 1: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.coxaAngle = value;
                            else
                                delete message.coxaAngle;
                            continue;
                        }
                    case 2: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.femurAngle = value;
                            else
                                delete message.femurAngle;
                            continue;
                        }
                    case 3: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.tibiaAngle = value;
                            else
                                delete message.tibiaAngle;
                            continue;
                        }
                    case 4: {
                            if (wireType !== 0)
                                break;
                            if (value = reader.bool())
                                message.isWorking = value;
                            else
                                delete message.isWorking;
                            continue;
                        }
                    }
                    reader.skipType(wireType, _depth, tag);
                    if (!reader.discardUnknown) {
                        $util.makeProp(message, "$unknowns", false);
                        (message.$unknowns || (message.$unknowns = [])).push(reader.raw(start, reader.pos));
                    }
                }
                if (length !== $undefined) {
                    if (reader.pos !== end)
                        throw $RangeError("index out of range");
                    reader.len = length;
                }
                if (_end !== $undefined)
                    throw $Error("missing end group");
                return message;
            };

            /**
             * Decodes a LegData message from the specified reader or buffer, length delimited.
             * @function decodeDelimited
             * @memberof robot.data.LegData
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @returns {robot.data.LegData & robot.data.LegData.$Shape} LegData
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            LegData.decodeDelimited = function(reader) {
                if (!(reader instanceof $Reader))
                    reader = new $Reader(reader);
                return this.decode(reader, reader.size());
            };

            /**
             * Verifies a LegData message.
             * @function verify
             * @memberof robot.data.LegData
             * @static
             * @param {Object.<string,*>} message Plain object to verify
             * @returns {string|null} `null` if valid, otherwise the reason why it is not
             */
            LegData.verify = function (message, _depth) {
                if (typeof message !== "object" || message === null)
                    return "object expected";
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    return "max depth exceeded";
                if (message.coxaAngle != null && $Object.hasOwnProperty.call(message, "coxaAngle"))
                    if (typeof message.coxaAngle !== "number")
                        return "coxaAngle: number expected";
                if (message.femurAngle != null && $Object.hasOwnProperty.call(message, "femurAngle"))
                    if (typeof message.femurAngle !== "number")
                        return "femurAngle: number expected";
                if (message.tibiaAngle != null && $Object.hasOwnProperty.call(message, "tibiaAngle"))
                    if (typeof message.tibiaAngle !== "number")
                        return "tibiaAngle: number expected";
                if (message.isWorking != null && $Object.hasOwnProperty.call(message, "isWorking"))
                    if (typeof message.isWorking !== "boolean")
                        return "isWorking: boolean expected";
                return null;
            };

            /**
             * Creates a LegData message from a plain object. Also converts values to their respective internal types.
             * @function fromObject
             * @memberof robot.data.LegData
             * @static
             * @param {Object.<string,*>} object Plain object
             * @returns {robot.data.LegData} LegData
             */
            LegData.fromObject = function (object, _depth) {
                if (object instanceof $root.robot.data.LegData)
                    return object;
                if (!$util.isObject(object))
                    throw $TypeError(".robot.data.LegData: object expected");
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let message = new $root.robot.data.LegData();
                if (object.coxaAngle != null)
                    if (!$Object.is($Number(object.coxaAngle), 0))
                        message.coxaAngle = $Number(object.coxaAngle);
                if (object.femurAngle != null)
                    if (!$Object.is($Number(object.femurAngle), 0))
                        message.femurAngle = $Number(object.femurAngle);
                if (object.tibiaAngle != null)
                    if (!$Object.is($Number(object.tibiaAngle), 0))
                        message.tibiaAngle = $Number(object.tibiaAngle);
                if (object.isWorking != null)
                    if (object.isWorking)
                        message.isWorking = $Boolean(object.isWorking);
                return message;
            };

            /**
             * Creates a plain object from a LegData message. Also converts values to other types if specified.
             * @function toObject
             * @memberof robot.data.LegData
             * @static
             * @param {robot.data.LegData} message LegData
             * @param {$protobuf.IConversionOptions} [options] Conversion options
             * @returns {Object.<string,*>} Plain object
             */
            LegData.toObject = function (message, options, _depth) {
                if (!options)
                    options = {};
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let object = {};
                if (options.defaults) {
                    object.coxaAngle = 0;
                    object.femurAngle = 0;
                    object.tibiaAngle = 0;
                    object.isWorking = false;
                }
                if (message.coxaAngle != null && $Object.hasOwnProperty.call(message, "coxaAngle"))
                    object.coxaAngle = options.json && !$isFinite(message.coxaAngle) ? $String(message.coxaAngle) : message.coxaAngle;
                if (message.femurAngle != null && $Object.hasOwnProperty.call(message, "femurAngle"))
                    object.femurAngle = options.json && !$isFinite(message.femurAngle) ? $String(message.femurAngle) : message.femurAngle;
                if (message.tibiaAngle != null && $Object.hasOwnProperty.call(message, "tibiaAngle"))
                    object.tibiaAngle = options.json && !$isFinite(message.tibiaAngle) ? $String(message.tibiaAngle) : message.tibiaAngle;
                if (message.isWorking != null && $Object.hasOwnProperty.call(message, "isWorking"))
                    object.isWorking = message.isWorking;
                return object;
            };

            /**
             * Converts this LegData to JSON.
             * @function toJSON
             * @memberof robot.data.LegData
             * @instance
             * @returns {Object.<string,*>} JSON object
             */
            LegData.prototype.toJSON = function() {
                return LegData.toObject(this, $protobuf.util.toJSONOptions);
            };

            /**
             * Gets the type url for LegData
             * @function getTypeUrl
             * @memberof robot.data.LegData
             * @static
             * @param {string} [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns {string} The type url
             */
            LegData.getTypeUrl = function(prefix) {
                if (prefix === $undefined)
                    prefix = "type.googleapis.com";
                return prefix + "/robot.data.LegData";
            };

            return LegData;
        })();

        data.Joystick = (function() {

            /**
             * Properties of a Joystick.
             * @typedef {Object} robot.data.Joystick.$Properties
             * @property {robot.data.Vector.$Properties|null} [position] Joystick position
             * @property {number|null} [yaw] Joystick yaw
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */

            /**
             * Properties of a Joystick.
             * @memberof robot.data
             * @interface IJoystick
             * @augments robot.data.Joystick.$Properties
             * @deprecated Use robot.data.Joystick.$Properties instead.
             */

            /**
             * Shape of a Joystick.
             * @typedef {robot.data.Joystick.$Properties} robot.data.Joystick.$Shape
             */

            /**
             * Constructs a new Joystick.
             * @memberof robot.data
             * @classdesc Represents a Joystick.
             * @constructor
             * @param {robot.data.Joystick.$Properties=} [properties] Properties to set
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */
            const Joystick = function (properties) {
                if (properties)
                    for (let keys = $Object.keys(properties), i = 0; i < keys.length; ++i)
                        if (properties[keys[i]] != null && keys[i] !== "__proto__")
                            this[keys[i]] = properties[keys[i]];
            };

            /**
             * Joystick position.
             * @member {robot.data.Vector.$Properties|null|undefined} position
             * @memberof robot.data.Joystick
             * @instance
             */
            Joystick.prototype.position = null;

            /**
             * Joystick yaw.
             * @member {number} yaw
             * @memberof robot.data.Joystick
             * @instance
             */
            Joystick.prototype.yaw = 0;

            /**
             * Creates a new Joystick instance using the specified properties.
             * @function create
             * @memberof robot.data.Joystick
             * @static
             * @param {robot.data.Joystick.$Properties=} [properties] Properties to set
             * @returns {robot.data.Joystick} Joystick instance
             * @type {{
             *   (properties: robot.data.Joystick.$Shape): robot.data.Joystick & robot.data.Joystick.$Shape;
             *   (properties?: robot.data.Joystick.$Properties): robot.data.Joystick;
             * }}
             */
            Joystick.create = function(properties) {
                return new Joystick(properties);
            };

            /**
             * Encodes the specified Joystick message. Does not implicitly {@link robot.data.Joystick.verify|verify} messages.
             * @function encode
             * @memberof robot.data.Joystick
             * @static
             * @param {robot.data.Joystick.$Properties} message Joystick message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Joystick.encode = function (message, writer, _depth) {
                if (!writer)
                    writer = $Writer.create();
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                if (message.position != null && $Object.hasOwnProperty.call(message, "position"))
                    $root.robot.data.Vector.encode(message.position, writer.uint32(/* id 1, wireType 2 =*/10).fork(), _depth + 1).ldelim();
                if (message.yaw != null && $Object.hasOwnProperty.call(message, "yaw") && !$Object.is(message.yaw, 0))
                    writer.uint32(/* id 2, wireType 5 =*/21).float(message.yaw);
                if (message.$unknowns != null && $Object.hasOwnProperty.call(message, "$unknowns"))
                    for (let i = 0; i < message.$unknowns.length; ++i)
                        writer.raw(message.$unknowns[i]);
                return writer;
            };

            /**
             * Encodes the specified Joystick message, length delimited. Does not implicitly {@link robot.data.Joystick.verify|verify} messages.
             * @function encodeDelimited
             * @memberof robot.data.Joystick
             * @static
             * @param {robot.data.Joystick.$Properties} message Joystick message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Joystick.encodeDelimited = function(message, writer) {
                return this.encode(message, (writer || $Writer.create()).fork()).ldelim();
            };

            /**
             * Decodes a Joystick message from the specified reader or buffer.
             * @function decode
             * @memberof robot.data.Joystick
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @param {number} [length] Message length if known beforehand
             * @returns {robot.data.Joystick & robot.data.Joystick.$Shape} Joystick
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Joystick.decode = function (reader, length, _end, _depth, _target) {
                if (!(reader instanceof $Reader))
                    reader = $Reader.create(reader);
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $Reader.recursionLimit)
                    throw $Error("max depth exceeded");
                let end, message, value;
                if (length === $undefined)
                    end = reader.len;
                else {
                    end = reader.pos + length;
                    if (end > reader.len)
                        throw $RangeError("index out of range");
                    length = reader.len;
                    reader.len = end;
                }
                message = _target || new $root.robot.data.Joystick();
                while (reader.pos < end) {
                    let start = reader.pos;
                    let tag = reader.tag();
                    if (tag === _end) {
                        _end = $undefined;
                        break;
                    }
                    let wireType = tag & 7;
                    switch (tag >>>= 3) {
                    case 1: {
                            if (wireType !== 2)
                                break;
                            message.position = $root.robot.data.Vector.decode(reader, reader.size(), $undefined, _depth + 1, message.position);
                            continue;
                        }
                    case 2: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.yaw = value;
                            else
                                delete message.yaw;
                            continue;
                        }
                    }
                    reader.skipType(wireType, _depth, tag);
                    if (!reader.discardUnknown) {
                        $util.makeProp(message, "$unknowns", false);
                        (message.$unknowns || (message.$unknowns = [])).push(reader.raw(start, reader.pos));
                    }
                }
                if (length !== $undefined) {
                    if (reader.pos !== end)
                        throw $RangeError("index out of range");
                    reader.len = length;
                }
                if (_end !== $undefined)
                    throw $Error("missing end group");
                return message;
            };

            /**
             * Decodes a Joystick message from the specified reader or buffer, length delimited.
             * @function decodeDelimited
             * @memberof robot.data.Joystick
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @returns {robot.data.Joystick & robot.data.Joystick.$Shape} Joystick
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Joystick.decodeDelimited = function(reader) {
                if (!(reader instanceof $Reader))
                    reader = new $Reader(reader);
                return this.decode(reader, reader.size());
            };

            /**
             * Verifies a Joystick message.
             * @function verify
             * @memberof robot.data.Joystick
             * @static
             * @param {Object.<string,*>} message Plain object to verify
             * @returns {string|null} `null` if valid, otherwise the reason why it is not
             */
            Joystick.verify = function (message, _depth) {
                if (typeof message !== "object" || message === null)
                    return "object expected";
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    return "max depth exceeded";
                if (message.position != null && $Object.hasOwnProperty.call(message, "position")) {
                    let error = $root.robot.data.Vector.verify(message.position, _depth + 1);
                    if (error)
                        return "position." + error;
                }
                if (message.yaw != null && $Object.hasOwnProperty.call(message, "yaw"))
                    if (typeof message.yaw !== "number")
                        return "yaw: number expected";
                return null;
            };

            /**
             * Creates a Joystick message from a plain object. Also converts values to their respective internal types.
             * @function fromObject
             * @memberof robot.data.Joystick
             * @static
             * @param {Object.<string,*>} object Plain object
             * @returns {robot.data.Joystick} Joystick
             */
            Joystick.fromObject = function (object, _depth) {
                if (object instanceof $root.robot.data.Joystick)
                    return object;
                if (!$util.isObject(object))
                    throw $TypeError(".robot.data.Joystick: object expected");
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let message = new $root.robot.data.Joystick();
                if (object.position != null) {
                    if (!$util.isObject(object.position))
                        throw $TypeError(".robot.data.Joystick.position: object expected");
                    message.position = $root.robot.data.Vector.fromObject(object.position, _depth + 1);
                }
                if (object.yaw != null)
                    if (!$Object.is($Number(object.yaw), 0))
                        message.yaw = $Number(object.yaw);
                return message;
            };

            /**
             * Creates a plain object from a Joystick message. Also converts values to other types if specified.
             * @function toObject
             * @memberof robot.data.Joystick
             * @static
             * @param {robot.data.Joystick} message Joystick
             * @param {$protobuf.IConversionOptions} [options] Conversion options
             * @returns {Object.<string,*>} Plain object
             */
            Joystick.toObject = function (message, options, _depth) {
                if (!options)
                    options = {};
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let object = {};
                if (options.defaults) {
                    object.position = null;
                    object.yaw = 0;
                }
                if (message.position != null && $Object.hasOwnProperty.call(message, "position"))
                    object.position = $root.robot.data.Vector.toObject(message.position, options, _depth + 1);
                if (message.yaw != null && $Object.hasOwnProperty.call(message, "yaw"))
                    object.yaw = options.json && !$isFinite(message.yaw) ? $String(message.yaw) : message.yaw;
                return object;
            };

            /**
             * Converts this Joystick to JSON.
             * @function toJSON
             * @memberof robot.data.Joystick
             * @instance
             * @returns {Object.<string,*>} JSON object
             */
            Joystick.prototype.toJSON = function() {
                return Joystick.toObject(this, $protobuf.util.toJSONOptions);
            };

            /**
             * Gets the type url for Joystick
             * @function getTypeUrl
             * @memberof robot.data.Joystick
             * @static
             * @param {string} [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns {string} The type url
             */
            Joystick.getTypeUrl = function(prefix) {
                if (prefix === $undefined)
                    prefix = "type.googleapis.com";
                return prefix + "/robot.data.Joystick";
            };

            return Joystick;
        })();

        data.Telemetry = (function() {

            /**
             * Properties of a Telemetry.
             * @typedef {Object} robot.data.Telemetry.$Properties
             * @property {number|null} [pitch] Telemetry pitch
             * @property {number|null} [roll] Telemetry roll
             * @property {number|null} [floorHeight] Telemetry floorHeight
             * @property {boolean|null} [isPowered] Telemetry isPowered
             * @property {number|null} [batteryPercentage] Telemetry batteryPercentage
             * @property {number|null} [currentWalkMode] Telemetry currentWalkMode
             * @property {robot.data.LegData.$Properties|null} [leftFront] Telemetry leftFront
             * @property {robot.data.LegData.$Properties|null} [leftMiddle] Telemetry leftMiddle
             * @property {robot.data.LegData.$Properties|null} [leftBack] Telemetry leftBack
             * @property {robot.data.LegData.$Properties|null} [rightFront] Telemetry rightFront
             * @property {robot.data.LegData.$Properties|null} [rightMiddle] Telemetry rightMiddle
             * @property {robot.data.LegData.$Properties|null} [rightBack] Telemetry rightBack
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */

            /**
             * Properties of a Telemetry.
             * @memberof robot.data
             * @interface ITelemetry
             * @augments robot.data.Telemetry.$Properties
             * @deprecated Use robot.data.Telemetry.$Properties instead.
             */

            /**
             * Shape of a Telemetry.
             * @typedef {robot.data.Telemetry.$Properties} robot.data.Telemetry.$Shape
             */

            /**
             * Constructs a new Telemetry.
             * @memberof robot.data
             * @classdesc Represents a Telemetry.
             * @constructor
             * @param {robot.data.Telemetry.$Properties=} [properties] Properties to set
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */
            const Telemetry = function (properties) {
                if (properties)
                    for (let keys = $Object.keys(properties), i = 0; i < keys.length; ++i)
                        if (properties[keys[i]] != null && keys[i] !== "__proto__")
                            this[keys[i]] = properties[keys[i]];
            };

            /**
             * Telemetry pitch.
             * @member {number} pitch
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.pitch = 0;

            /**
             * Telemetry roll.
             * @member {number} roll
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.roll = 0;

            /**
             * Telemetry floorHeight.
             * @member {number} floorHeight
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.floorHeight = 0;

            /**
             * Telemetry isPowered.
             * @member {boolean} isPowered
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.isPowered = false;

            /**
             * Telemetry batteryPercentage.
             * @member {number} batteryPercentage
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.batteryPercentage = 0;

            /**
             * Telemetry currentWalkMode.
             * @member {number} currentWalkMode
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.currentWalkMode = 0;

            /**
             * Telemetry leftFront.
             * @member {robot.data.LegData.$Properties|null|undefined} leftFront
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.leftFront = null;

            /**
             * Telemetry leftMiddle.
             * @member {robot.data.LegData.$Properties|null|undefined} leftMiddle
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.leftMiddle = null;

            /**
             * Telemetry leftBack.
             * @member {robot.data.LegData.$Properties|null|undefined} leftBack
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.leftBack = null;

            /**
             * Telemetry rightFront.
             * @member {robot.data.LegData.$Properties|null|undefined} rightFront
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.rightFront = null;

            /**
             * Telemetry rightMiddle.
             * @member {robot.data.LegData.$Properties|null|undefined} rightMiddle
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.rightMiddle = null;

            /**
             * Telemetry rightBack.
             * @member {robot.data.LegData.$Properties|null|undefined} rightBack
             * @memberof robot.data.Telemetry
             * @instance
             */
            Telemetry.prototype.rightBack = null;

            /**
             * Creates a new Telemetry instance using the specified properties.
             * @function create
             * @memberof robot.data.Telemetry
             * @static
             * @param {robot.data.Telemetry.$Properties=} [properties] Properties to set
             * @returns {robot.data.Telemetry} Telemetry instance
             * @type {{
             *   (properties: robot.data.Telemetry.$Shape): robot.data.Telemetry & robot.data.Telemetry.$Shape;
             *   (properties?: robot.data.Telemetry.$Properties): robot.data.Telemetry;
             * }}
             */
            Telemetry.create = function(properties) {
                return new Telemetry(properties);
            };

            /**
             * Encodes the specified Telemetry message. Does not implicitly {@link robot.data.Telemetry.verify|verify} messages.
             * @function encode
             * @memberof robot.data.Telemetry
             * @static
             * @param {robot.data.Telemetry.$Properties} message Telemetry message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Telemetry.encode = function (message, writer, _depth) {
                if (!writer)
                    writer = $Writer.create();
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                if (message.pitch != null && $Object.hasOwnProperty.call(message, "pitch") && !$Object.is(message.pitch, 0))
                    writer.uint32(/* id 1, wireType 5 =*/13).float(message.pitch);
                if (message.roll != null && $Object.hasOwnProperty.call(message, "roll") && !$Object.is(message.roll, 0))
                    writer.uint32(/* id 2, wireType 5 =*/21).float(message.roll);
                if (message.floorHeight != null && $Object.hasOwnProperty.call(message, "floorHeight") && !$Object.is(message.floorHeight, 0))
                    writer.uint32(/* id 3, wireType 5 =*/29).float(message.floorHeight);
                if (message.isPowered != null && $Object.hasOwnProperty.call(message, "isPowered") && message.isPowered !== false)
                    writer.uint32(/* id 4, wireType 0 =*/32).bool(message.isPowered);
                if (message.batteryPercentage != null && $Object.hasOwnProperty.call(message, "batteryPercentage") && !$Object.is(message.batteryPercentage, 0))
                    writer.uint32(/* id 5, wireType 5 =*/45).float(message.batteryPercentage);
                if (message.currentWalkMode != null && $Object.hasOwnProperty.call(message, "currentWalkMode") && message.currentWalkMode !== 0)
                    writer.uint32(/* id 6, wireType 0 =*/48).uint32(message.currentWalkMode);
                if (message.leftFront != null && $Object.hasOwnProperty.call(message, "leftFront"))
                    $root.robot.data.LegData.encode(message.leftFront, writer.uint32(/* id 7, wireType 2 =*/58).fork(), _depth + 1).ldelim();
                if (message.leftMiddle != null && $Object.hasOwnProperty.call(message, "leftMiddle"))
                    $root.robot.data.LegData.encode(message.leftMiddle, writer.uint32(/* id 8, wireType 2 =*/66).fork(), _depth + 1).ldelim();
                if (message.leftBack != null && $Object.hasOwnProperty.call(message, "leftBack"))
                    $root.robot.data.LegData.encode(message.leftBack, writer.uint32(/* id 9, wireType 2 =*/74).fork(), _depth + 1).ldelim();
                if (message.rightFront != null && $Object.hasOwnProperty.call(message, "rightFront"))
                    $root.robot.data.LegData.encode(message.rightFront, writer.uint32(/* id 10, wireType 2 =*/82).fork(), _depth + 1).ldelim();
                if (message.rightMiddle != null && $Object.hasOwnProperty.call(message, "rightMiddle"))
                    $root.robot.data.LegData.encode(message.rightMiddle, writer.uint32(/* id 11, wireType 2 =*/90).fork(), _depth + 1).ldelim();
                if (message.rightBack != null && $Object.hasOwnProperty.call(message, "rightBack"))
                    $root.robot.data.LegData.encode(message.rightBack, writer.uint32(/* id 12, wireType 2 =*/98).fork(), _depth + 1).ldelim();
                if (message.$unknowns != null && $Object.hasOwnProperty.call(message, "$unknowns"))
                    for (let i = 0; i < message.$unknowns.length; ++i)
                        writer.raw(message.$unknowns[i]);
                return writer;
            };

            /**
             * Encodes the specified Telemetry message, length delimited. Does not implicitly {@link robot.data.Telemetry.verify|verify} messages.
             * @function encodeDelimited
             * @memberof robot.data.Telemetry
             * @static
             * @param {robot.data.Telemetry.$Properties} message Telemetry message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Telemetry.encodeDelimited = function(message, writer) {
                return this.encode(message, (writer || $Writer.create()).fork()).ldelim();
            };

            /**
             * Decodes a Telemetry message from the specified reader or buffer.
             * @function decode
             * @memberof robot.data.Telemetry
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @param {number} [length] Message length if known beforehand
             * @returns {robot.data.Telemetry & robot.data.Telemetry.$Shape} Telemetry
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Telemetry.decode = function (reader, length, _end, _depth, _target) {
                if (!(reader instanceof $Reader))
                    reader = $Reader.create(reader);
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $Reader.recursionLimit)
                    throw $Error("max depth exceeded");
                let end, message, value;
                if (length === $undefined)
                    end = reader.len;
                else {
                    end = reader.pos + length;
                    if (end > reader.len)
                        throw $RangeError("index out of range");
                    length = reader.len;
                    reader.len = end;
                }
                message = _target || new $root.robot.data.Telemetry();
                while (reader.pos < end) {
                    let start = reader.pos;
                    let tag = reader.tag();
                    if (tag === _end) {
                        _end = $undefined;
                        break;
                    }
                    let wireType = tag & 7;
                    switch (tag >>>= 3) {
                    case 1: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.pitch = value;
                            else
                                delete message.pitch;
                            continue;
                        }
                    case 2: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.roll = value;
                            else
                                delete message.roll;
                            continue;
                        }
                    case 3: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.floorHeight = value;
                            else
                                delete message.floorHeight;
                            continue;
                        }
                    case 4: {
                            if (wireType !== 0)
                                break;
                            if (value = reader.bool())
                                message.isPowered = value;
                            else
                                delete message.isPowered;
                            continue;
                        }
                    case 5: {
                            if (wireType !== 5)
                                break;
                            if (!$Object.is(value = reader.float(), 0))
                                message.batteryPercentage = value;
                            else
                                delete message.batteryPercentage;
                            continue;
                        }
                    case 6: {
                            if (wireType !== 0)
                                break;
                            if (value = reader.uint32())
                                message.currentWalkMode = value;
                            else
                                delete message.currentWalkMode;
                            continue;
                        }
                    case 7: {
                            if (wireType !== 2)
                                break;
                            message.leftFront = $root.robot.data.LegData.decode(reader, reader.size(), $undefined, _depth + 1, message.leftFront);
                            continue;
                        }
                    case 8: {
                            if (wireType !== 2)
                                break;
                            message.leftMiddle = $root.robot.data.LegData.decode(reader, reader.size(), $undefined, _depth + 1, message.leftMiddle);
                            continue;
                        }
                    case 9: {
                            if (wireType !== 2)
                                break;
                            message.leftBack = $root.robot.data.LegData.decode(reader, reader.size(), $undefined, _depth + 1, message.leftBack);
                            continue;
                        }
                    case 10: {
                            if (wireType !== 2)
                                break;
                            message.rightFront = $root.robot.data.LegData.decode(reader, reader.size(), $undefined, _depth + 1, message.rightFront);
                            continue;
                        }
                    case 11: {
                            if (wireType !== 2)
                                break;
                            message.rightMiddle = $root.robot.data.LegData.decode(reader, reader.size(), $undefined, _depth + 1, message.rightMiddle);
                            continue;
                        }
                    case 12: {
                            if (wireType !== 2)
                                break;
                            message.rightBack = $root.robot.data.LegData.decode(reader, reader.size(), $undefined, _depth + 1, message.rightBack);
                            continue;
                        }
                    }
                    reader.skipType(wireType, _depth, tag);
                    if (!reader.discardUnknown) {
                        $util.makeProp(message, "$unknowns", false);
                        (message.$unknowns || (message.$unknowns = [])).push(reader.raw(start, reader.pos));
                    }
                }
                if (length !== $undefined) {
                    if (reader.pos !== end)
                        throw $RangeError("index out of range");
                    reader.len = length;
                }
                if (_end !== $undefined)
                    throw $Error("missing end group");
                return message;
            };

            /**
             * Decodes a Telemetry message from the specified reader or buffer, length delimited.
             * @function decodeDelimited
             * @memberof robot.data.Telemetry
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @returns {robot.data.Telemetry & robot.data.Telemetry.$Shape} Telemetry
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Telemetry.decodeDelimited = function(reader) {
                if (!(reader instanceof $Reader))
                    reader = new $Reader(reader);
                return this.decode(reader, reader.size());
            };

            /**
             * Verifies a Telemetry message.
             * @function verify
             * @memberof robot.data.Telemetry
             * @static
             * @param {Object.<string,*>} message Plain object to verify
             * @returns {string|null} `null` if valid, otherwise the reason why it is not
             */
            Telemetry.verify = function (message, _depth) {
                if (typeof message !== "object" || message === null)
                    return "object expected";
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    return "max depth exceeded";
                if (message.pitch != null && $Object.hasOwnProperty.call(message, "pitch"))
                    if (typeof message.pitch !== "number")
                        return "pitch: number expected";
                if (message.roll != null && $Object.hasOwnProperty.call(message, "roll"))
                    if (typeof message.roll !== "number")
                        return "roll: number expected";
                if (message.floorHeight != null && $Object.hasOwnProperty.call(message, "floorHeight"))
                    if (typeof message.floorHeight !== "number")
                        return "floorHeight: number expected";
                if (message.isPowered != null && $Object.hasOwnProperty.call(message, "isPowered"))
                    if (typeof message.isPowered !== "boolean")
                        return "isPowered: boolean expected";
                if (message.batteryPercentage != null && $Object.hasOwnProperty.call(message, "batteryPercentage"))
                    if (typeof message.batteryPercentage !== "number")
                        return "batteryPercentage: number expected";
                if (message.currentWalkMode != null && $Object.hasOwnProperty.call(message, "currentWalkMode"))
                    if (!$util.isInteger(message.currentWalkMode))
                        return "currentWalkMode: integer expected";
                if (message.leftFront != null && $Object.hasOwnProperty.call(message, "leftFront")) {
                    let error = $root.robot.data.LegData.verify(message.leftFront, _depth + 1);
                    if (error)
                        return "leftFront." + error;
                }
                if (message.leftMiddle != null && $Object.hasOwnProperty.call(message, "leftMiddle")) {
                    let error = $root.robot.data.LegData.verify(message.leftMiddle, _depth + 1);
                    if (error)
                        return "leftMiddle." + error;
                }
                if (message.leftBack != null && $Object.hasOwnProperty.call(message, "leftBack")) {
                    let error = $root.robot.data.LegData.verify(message.leftBack, _depth + 1);
                    if (error)
                        return "leftBack." + error;
                }
                if (message.rightFront != null && $Object.hasOwnProperty.call(message, "rightFront")) {
                    let error = $root.robot.data.LegData.verify(message.rightFront, _depth + 1);
                    if (error)
                        return "rightFront." + error;
                }
                if (message.rightMiddle != null && $Object.hasOwnProperty.call(message, "rightMiddle")) {
                    let error = $root.robot.data.LegData.verify(message.rightMiddle, _depth + 1);
                    if (error)
                        return "rightMiddle." + error;
                }
                if (message.rightBack != null && $Object.hasOwnProperty.call(message, "rightBack")) {
                    let error = $root.robot.data.LegData.verify(message.rightBack, _depth + 1);
                    if (error)
                        return "rightBack." + error;
                }
                return null;
            };

            /**
             * Creates a Telemetry message from a plain object. Also converts values to their respective internal types.
             * @function fromObject
             * @memberof robot.data.Telemetry
             * @static
             * @param {Object.<string,*>} object Plain object
             * @returns {robot.data.Telemetry} Telemetry
             */
            Telemetry.fromObject = function (object, _depth) {
                if (object instanceof $root.robot.data.Telemetry)
                    return object;
                if (!$util.isObject(object))
                    throw $TypeError(".robot.data.Telemetry: object expected");
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let message = new $root.robot.data.Telemetry();
                if (object.pitch != null)
                    if (!$Object.is($Number(object.pitch), 0))
                        message.pitch = $Number(object.pitch);
                if (object.roll != null)
                    if (!$Object.is($Number(object.roll), 0))
                        message.roll = $Number(object.roll);
                if (object.floorHeight != null)
                    if (!$Object.is($Number(object.floorHeight), 0))
                        message.floorHeight = $Number(object.floorHeight);
                if (object.isPowered != null)
                    if (object.isPowered)
                        message.isPowered = $Boolean(object.isPowered);
                if (object.batteryPercentage != null)
                    if (!$Object.is($Number(object.batteryPercentage), 0))
                        message.batteryPercentage = $Number(object.batteryPercentage);
                if (object.currentWalkMode != null)
                    if ($Number(object.currentWalkMode) !== 0)
                        message.currentWalkMode = object.currentWalkMode >>> 0;
                if (object.leftFront != null) {
                    if (!$util.isObject(object.leftFront))
                        throw $TypeError(".robot.data.Telemetry.leftFront: object expected");
                    message.leftFront = $root.robot.data.LegData.fromObject(object.leftFront, _depth + 1);
                }
                if (object.leftMiddle != null) {
                    if (!$util.isObject(object.leftMiddle))
                        throw $TypeError(".robot.data.Telemetry.leftMiddle: object expected");
                    message.leftMiddle = $root.robot.data.LegData.fromObject(object.leftMiddle, _depth + 1);
                }
                if (object.leftBack != null) {
                    if (!$util.isObject(object.leftBack))
                        throw $TypeError(".robot.data.Telemetry.leftBack: object expected");
                    message.leftBack = $root.robot.data.LegData.fromObject(object.leftBack, _depth + 1);
                }
                if (object.rightFront != null) {
                    if (!$util.isObject(object.rightFront))
                        throw $TypeError(".robot.data.Telemetry.rightFront: object expected");
                    message.rightFront = $root.robot.data.LegData.fromObject(object.rightFront, _depth + 1);
                }
                if (object.rightMiddle != null) {
                    if (!$util.isObject(object.rightMiddle))
                        throw $TypeError(".robot.data.Telemetry.rightMiddle: object expected");
                    message.rightMiddle = $root.robot.data.LegData.fromObject(object.rightMiddle, _depth + 1);
                }
                if (object.rightBack != null) {
                    if (!$util.isObject(object.rightBack))
                        throw $TypeError(".robot.data.Telemetry.rightBack: object expected");
                    message.rightBack = $root.robot.data.LegData.fromObject(object.rightBack, _depth + 1);
                }
                return message;
            };

            /**
             * Creates a plain object from a Telemetry message. Also converts values to other types if specified.
             * @function toObject
             * @memberof robot.data.Telemetry
             * @static
             * @param {robot.data.Telemetry} message Telemetry
             * @param {$protobuf.IConversionOptions} [options] Conversion options
             * @returns {Object.<string,*>} Plain object
             */
            Telemetry.toObject = function (message, options, _depth) {
                if (!options)
                    options = {};
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let object = {};
                if (options.defaults) {
                    object.pitch = 0;
                    object.roll = 0;
                    object.floorHeight = 0;
                    object.isPowered = false;
                    object.batteryPercentage = 0;
                    object.currentWalkMode = 0;
                    object.leftFront = null;
                    object.leftMiddle = null;
                    object.leftBack = null;
                    object.rightFront = null;
                    object.rightMiddle = null;
                    object.rightBack = null;
                }
                if (message.pitch != null && $Object.hasOwnProperty.call(message, "pitch"))
                    object.pitch = options.json && !$isFinite(message.pitch) ? $String(message.pitch) : message.pitch;
                if (message.roll != null && $Object.hasOwnProperty.call(message, "roll"))
                    object.roll = options.json && !$isFinite(message.roll) ? $String(message.roll) : message.roll;
                if (message.floorHeight != null && $Object.hasOwnProperty.call(message, "floorHeight"))
                    object.floorHeight = options.json && !$isFinite(message.floorHeight) ? $String(message.floorHeight) : message.floorHeight;
                if (message.isPowered != null && $Object.hasOwnProperty.call(message, "isPowered"))
                    object.isPowered = message.isPowered;
                if (message.batteryPercentage != null && $Object.hasOwnProperty.call(message, "batteryPercentage"))
                    object.batteryPercentage = options.json && !$isFinite(message.batteryPercentage) ? $String(message.batteryPercentage) : message.batteryPercentage;
                if (message.currentWalkMode != null && $Object.hasOwnProperty.call(message, "currentWalkMode"))
                    object.currentWalkMode = message.currentWalkMode;
                if (message.leftFront != null && $Object.hasOwnProperty.call(message, "leftFront"))
                    object.leftFront = $root.robot.data.LegData.toObject(message.leftFront, options, _depth + 1);
                if (message.leftMiddle != null && $Object.hasOwnProperty.call(message, "leftMiddle"))
                    object.leftMiddle = $root.robot.data.LegData.toObject(message.leftMiddle, options, _depth + 1);
                if (message.leftBack != null && $Object.hasOwnProperty.call(message, "leftBack"))
                    object.leftBack = $root.robot.data.LegData.toObject(message.leftBack, options, _depth + 1);
                if (message.rightFront != null && $Object.hasOwnProperty.call(message, "rightFront"))
                    object.rightFront = $root.robot.data.LegData.toObject(message.rightFront, options, _depth + 1);
                if (message.rightMiddle != null && $Object.hasOwnProperty.call(message, "rightMiddle"))
                    object.rightMiddle = $root.robot.data.LegData.toObject(message.rightMiddle, options, _depth + 1);
                if (message.rightBack != null && $Object.hasOwnProperty.call(message, "rightBack"))
                    object.rightBack = $root.robot.data.LegData.toObject(message.rightBack, options, _depth + 1);
                return object;
            };

            /**
             * Converts this Telemetry to JSON.
             * @function toJSON
             * @memberof robot.data.Telemetry
             * @instance
             * @returns {Object.<string,*>} JSON object
             */
            Telemetry.prototype.toJSON = function() {
                return Telemetry.toObject(this, $protobuf.util.toJSONOptions);
            };

            /**
             * Gets the type url for Telemetry
             * @function getTypeUrl
             * @memberof robot.data.Telemetry
             * @static
             * @param {string} [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns {string} The type url
             */
            Telemetry.getTypeUrl = function(prefix) {
                if (prefix === $undefined)
                    prefix = "type.googleapis.com";
                return prefix + "/robot.data.Telemetry";
            };

            return Telemetry;
        })();

        data.Alert = (function() {

            /**
             * Properties of an Alert.
             * @typedef {Object} robot.data.Alert.$Properties
             * @property {string|null} [message] Alert message
             * @property {number|null} [code] Alert code
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */

            /**
             * Properties of an Alert.
             * @memberof robot.data
             * @interface IAlert
             * @augments robot.data.Alert.$Properties
             * @deprecated Use robot.data.Alert.$Properties instead.
             */

            /**
             * Shape of an Alert.
             * @typedef {robot.data.Alert.$Properties} robot.data.Alert.$Shape
             */

            /**
             * Constructs a new Alert.
             * @memberof robot.data
             * @classdesc Represents an Alert.
             * @constructor
             * @param {robot.data.Alert.$Properties=} [properties] Properties to set
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */
            const Alert = function (properties) {
                if (properties)
                    for (let keys = $Object.keys(properties), i = 0; i < keys.length; ++i)
                        if (properties[keys[i]] != null && keys[i] !== "__proto__")
                            this[keys[i]] = properties[keys[i]];
            };

            /**
             * Alert message.
             * @member {string} message
             * @memberof robot.data.Alert
             * @instance
             */
            Alert.prototype.message = "";

            /**
             * Alert code.
             * @member {number} code
             * @memberof robot.data.Alert
             * @instance
             */
            Alert.prototype.code = 0;

            /**
             * Creates a new Alert instance using the specified properties.
             * @function create
             * @memberof robot.data.Alert
             * @static
             * @param {robot.data.Alert.$Properties=} [properties] Properties to set
             * @returns {robot.data.Alert} Alert instance
             * @type {{
             *   (properties: robot.data.Alert.$Shape): robot.data.Alert & robot.data.Alert.$Shape;
             *   (properties?: robot.data.Alert.$Properties): robot.data.Alert;
             * }}
             */
            Alert.create = function(properties) {
                return new Alert(properties);
            };

            /**
             * Encodes the specified Alert message. Does not implicitly {@link robot.data.Alert.verify|verify} messages.
             * @function encode
             * @memberof robot.data.Alert
             * @static
             * @param {robot.data.Alert.$Properties} message Alert message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Alert.encode = function (message, writer, _depth) {
                if (!writer)
                    writer = $Writer.create();
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                if (message.message != null && $Object.hasOwnProperty.call(message, "message") && message.message !== "")
                    writer.uint32(/* id 1, wireType 2 =*/10).string(message.message);
                if (message.code != null && $Object.hasOwnProperty.call(message, "code") && message.code !== 0)
                    writer.uint32(/* id 2, wireType 0 =*/16).uint32(message.code);
                if (message.$unknowns != null && $Object.hasOwnProperty.call(message, "$unknowns"))
                    for (let i = 0; i < message.$unknowns.length; ++i)
                        writer.raw(message.$unknowns[i]);
                return writer;
            };

            /**
             * Encodes the specified Alert message, length delimited. Does not implicitly {@link robot.data.Alert.verify|verify} messages.
             * @function encodeDelimited
             * @memberof robot.data.Alert
             * @static
             * @param {robot.data.Alert.$Properties} message Alert message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            Alert.encodeDelimited = function(message, writer) {
                return this.encode(message, (writer || $Writer.create()).fork()).ldelim();
            };

            /**
             * Decodes an Alert message from the specified reader or buffer.
             * @function decode
             * @memberof robot.data.Alert
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @param {number} [length] Message length if known beforehand
             * @returns {robot.data.Alert & robot.data.Alert.$Shape} Alert
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Alert.decode = function (reader, length, _end, _depth, _target) {
                if (!(reader instanceof $Reader))
                    reader = $Reader.create(reader);
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $Reader.recursionLimit)
                    throw $Error("max depth exceeded");
                let end, message, value;
                if (length === $undefined)
                    end = reader.len;
                else {
                    end = reader.pos + length;
                    if (end > reader.len)
                        throw $RangeError("index out of range");
                    length = reader.len;
                    reader.len = end;
                }
                message = _target || new $root.robot.data.Alert();
                while (reader.pos < end) {
                    let start = reader.pos;
                    let tag = reader.tag();
                    if (tag === _end) {
                        _end = $undefined;
                        break;
                    }
                    let wireType = tag & 7;
                    switch (tag >>>= 3) {
                    case 1: {
                            if (wireType !== 2)
                                break;
                            if ((value = reader.stringVerify()).length)
                                message.message = value;
                            else
                                delete message.message;
                            continue;
                        }
                    case 2: {
                            if (wireType !== 0)
                                break;
                            if (value = reader.uint32())
                                message.code = value;
                            else
                                delete message.code;
                            continue;
                        }
                    }
                    reader.skipType(wireType, _depth, tag);
                    if (!reader.discardUnknown) {
                        $util.makeProp(message, "$unknowns", false);
                        (message.$unknowns || (message.$unknowns = [])).push(reader.raw(start, reader.pos));
                    }
                }
                if (length !== $undefined) {
                    if (reader.pos !== end)
                        throw $RangeError("index out of range");
                    reader.len = length;
                }
                if (_end !== $undefined)
                    throw $Error("missing end group");
                return message;
            };

            /**
             * Decodes an Alert message from the specified reader or buffer, length delimited.
             * @function decodeDelimited
             * @memberof robot.data.Alert
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @returns {robot.data.Alert & robot.data.Alert.$Shape} Alert
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            Alert.decodeDelimited = function(reader) {
                if (!(reader instanceof $Reader))
                    reader = new $Reader(reader);
                return this.decode(reader, reader.size());
            };

            /**
             * Verifies an Alert message.
             * @function verify
             * @memberof robot.data.Alert
             * @static
             * @param {Object.<string,*>} message Plain object to verify
             * @returns {string|null} `null` if valid, otherwise the reason why it is not
             */
            Alert.verify = function (message, _depth) {
                if (typeof message !== "object" || message === null)
                    return "object expected";
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    return "max depth exceeded";
                if (message.message != null && $Object.hasOwnProperty.call(message, "message"))
                    if (!$util.isString(message.message))
                        return "message: string expected";
                if (message.code != null && $Object.hasOwnProperty.call(message, "code"))
                    if (!$util.isInteger(message.code))
                        return "code: integer expected";
                return null;
            };

            /**
             * Creates an Alert message from a plain object. Also converts values to their respective internal types.
             * @function fromObject
             * @memberof robot.data.Alert
             * @static
             * @param {Object.<string,*>} object Plain object
             * @returns {robot.data.Alert} Alert
             */
            Alert.fromObject = function (object, _depth) {
                if (object instanceof $root.robot.data.Alert)
                    return object;
                if (!$util.isObject(object))
                    throw $TypeError(".robot.data.Alert: object expected");
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let message = new $root.robot.data.Alert();
                if (object.message != null)
                    if (typeof object.message !== "string" || object.message.length)
                        message.message = $String(object.message);
                if (object.code != null)
                    if ($Number(object.code) !== 0)
                        message.code = object.code >>> 0;
                return message;
            };

            /**
             * Creates a plain object from an Alert message. Also converts values to other types if specified.
             * @function toObject
             * @memberof robot.data.Alert
             * @static
             * @param {robot.data.Alert} message Alert
             * @param {$protobuf.IConversionOptions} [options] Conversion options
             * @returns {Object.<string,*>} Plain object
             */
            Alert.toObject = function (message, options, _depth) {
                if (!options)
                    options = {};
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let object = {};
                if (options.defaults) {
                    object.message = "";
                    object.code = 0;
                }
                if (message.message != null && $Object.hasOwnProperty.call(message, "message"))
                    object.message = message.message;
                if (message.code != null && $Object.hasOwnProperty.call(message, "code"))
                    object.code = message.code;
                return object;
            };

            /**
             * Converts this Alert to JSON.
             * @function toJSON
             * @memberof robot.data.Alert
             * @instance
             * @returns {Object.<string,*>} JSON object
             */
            Alert.prototype.toJSON = function() {
                return Alert.toObject(this, $protobuf.util.toJSONOptions);
            };

            /**
             * Gets the type url for Alert
             * @function getTypeUrl
             * @memberof robot.data.Alert
             * @static
             * @param {string} [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns {string} The type url
             */
            Alert.getTypeUrl = function(prefix) {
                if (prefix === $undefined)
                    prefix = "type.googleapis.com";
                return prefix + "/robot.data.Alert";
            };

            return Alert;
        })();

        data.ServerMessage = (function() {

            /**
             * Properties of a ServerMessage.
             * @typedef {Object} robot.data.ServerMessage.$Properties
             * @property {robot.data.Telemetry.$Properties|null} [telemetry] ServerMessage telemetry
             * @property {robot.data.Alert.$Properties|null} [alert] ServerMessage alert
             * @property {"telemetry"|"alert"} [payload] ServerMessage payload
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */

            /**
             * Properties of a ServerMessage.
             * @memberof robot.data
             * @interface IServerMessage
             * @augments robot.data.ServerMessage.$Properties
             * @deprecated Use robot.data.ServerMessage.$Properties instead.
             */

            /**
             * Narrowed shape of a ServerMessage.
             * @typedef {{
             *   telemetry?: robot.data.Telemetry.$Shape|null;
             *   alert?: robot.data.Alert.$Shape|null;
             *   $unknowns?: Array.<Uint8Array>;
             * } & (
             *   ({ payload?: undefined; telemetry?: null; alert?: null }|{ payload?: "telemetry"; telemetry: robot.data.Telemetry.$Shape; alert?: null }|{ payload?: "alert"; telemetry?: null; alert: robot.data.Alert.$Shape })
             * )} robot.data.ServerMessage.$Shape
             */

            /**
             * Constructs a new ServerMessage.
             * @memberof robot.data
             * @classdesc Represents a ServerMessage.
             * @constructor
             * @param {robot.data.ServerMessage.$Properties=} [properties] Properties to set
             * @property {Array.<Uint8Array>} [$unknowns] Unknown fields preserved while decoding when enabled
             */
            const ServerMessage = function (properties) {
                if (properties)
                    for (let keys = $Object.keys(properties), i = 0; i < keys.length; ++i)
                        if (properties[keys[i]] != null && keys[i] !== "__proto__")
                            this[keys[i]] = properties[keys[i]];
            };

            /**
             * ServerMessage telemetry.
             * @member {robot.data.Telemetry.$Properties|null|undefined} telemetry
             * @memberof robot.data.ServerMessage
             * @instance
             */
            ServerMessage.prototype.telemetry = null;

            /**
             * ServerMessage alert.
             * @member {robot.data.Alert.$Properties|null|undefined} alert
             * @memberof robot.data.ServerMessage
             * @instance
             */
            ServerMessage.prototype.alert = null;

            // OneOf field names bound to virtual getters and setters
            let $oneOfFields;

            /**
             * ServerMessage payload.
             * @member {"telemetry"|"alert"|undefined} payload
             * @memberof robot.data.ServerMessage
             * @instance
             */
            $Object.defineProperty(ServerMessage.prototype, "payload", {
                get: $util.oneOfGetter($oneOfFields = ["telemetry", "alert"]),
                set: $util.oneOfSetter($oneOfFields)
            });

            /**
             * Creates a new ServerMessage instance using the specified properties.
             * @function create
             * @memberof robot.data.ServerMessage
             * @static
             * @param {robot.data.ServerMessage.$Properties=} [properties] Properties to set
             * @returns {robot.data.ServerMessage} ServerMessage instance
             * @type {{
             *   (properties: robot.data.ServerMessage.$Shape): robot.data.ServerMessage & robot.data.ServerMessage.$Shape;
             *   (properties?: robot.data.ServerMessage.$Properties): robot.data.ServerMessage;
             * }}
             */
            ServerMessage.create = function(properties) {
                return new ServerMessage(properties);
            };

            /**
             * Encodes the specified ServerMessage message. Does not implicitly {@link robot.data.ServerMessage.verify|verify} messages.
             * @function encode
             * @memberof robot.data.ServerMessage
             * @static
             * @param {robot.data.ServerMessage.$Properties} message ServerMessage message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            ServerMessage.encode = function (message, writer, _depth) {
                if (!writer)
                    writer = $Writer.create();
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                if (message.telemetry != null && $Object.hasOwnProperty.call(message, "telemetry"))
                    $root.robot.data.Telemetry.encode(message.telemetry, writer.uint32(/* id 1, wireType 2 =*/10).fork(), _depth + 1).ldelim();
                if (message.alert != null && $Object.hasOwnProperty.call(message, "alert"))
                    $root.robot.data.Alert.encode(message.alert, writer.uint32(/* id 2, wireType 2 =*/18).fork(), _depth + 1).ldelim();
                if (message.$unknowns != null && $Object.hasOwnProperty.call(message, "$unknowns"))
                    for (let i = 0; i < message.$unknowns.length; ++i)
                        writer.raw(message.$unknowns[i]);
                return writer;
            };

            /**
             * Encodes the specified ServerMessage message, length delimited. Does not implicitly {@link robot.data.ServerMessage.verify|verify} messages.
             * @function encodeDelimited
             * @memberof robot.data.ServerMessage
             * @static
             * @param {robot.data.ServerMessage.$Properties} message ServerMessage message or plain object to encode
             * @param {$protobuf.Writer} [writer] Writer to encode to
             * @returns {$protobuf.Writer} Writer
             */
            ServerMessage.encodeDelimited = function(message, writer) {
                return this.encode(message, (writer || $Writer.create()).fork()).ldelim();
            };

            /**
             * Decodes a ServerMessage message from the specified reader or buffer.
             * @function decode
             * @memberof robot.data.ServerMessage
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @param {number} [length] Message length if known beforehand
             * @returns {robot.data.ServerMessage & robot.data.ServerMessage.$Shape} ServerMessage
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            ServerMessage.decode = function (reader, length, _end, _depth, _target) {
                if (!(reader instanceof $Reader))
                    reader = $Reader.create(reader);
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $Reader.recursionLimit)
                    throw $Error("max depth exceeded");
                let end, message;
                if (length === $undefined)
                    end = reader.len;
                else {
                    end = reader.pos + length;
                    if (end > reader.len)
                        throw $RangeError("index out of range");
                    length = reader.len;
                    reader.len = end;
                }
                message = _target || new $root.robot.data.ServerMessage();
                while (reader.pos < end) {
                    let start = reader.pos;
                    let tag = reader.tag();
                    if (tag === _end) {
                        _end = $undefined;
                        break;
                    }
                    let wireType = tag & 7;
                    switch (tag >>>= 3) {
                    case 1: {
                            if (wireType !== 2)
                                break;
                            message.telemetry = $root.robot.data.Telemetry.decode(reader, reader.size(), $undefined, _depth + 1, message.telemetry);
                            message.payload = "telemetry";
                            continue;
                        }
                    case 2: {
                            if (wireType !== 2)
                                break;
                            message.alert = $root.robot.data.Alert.decode(reader, reader.size(), $undefined, _depth + 1, message.alert);
                            message.payload = "alert";
                            continue;
                        }
                    }
                    reader.skipType(wireType, _depth, tag);
                    if (!reader.discardUnknown) {
                        $util.makeProp(message, "$unknowns", false);
                        (message.$unknowns || (message.$unknowns = [])).push(reader.raw(start, reader.pos));
                    }
                }
                if (length !== $undefined) {
                    if (reader.pos !== end)
                        throw $RangeError("index out of range");
                    reader.len = length;
                }
                if (_end !== $undefined)
                    throw $Error("missing end group");
                return message;
            };

            /**
             * Decodes a ServerMessage message from the specified reader or buffer, length delimited.
             * @function decodeDelimited
             * @memberof robot.data.ServerMessage
             * @static
             * @param {$protobuf.Reader|Uint8Array} reader Reader or buffer to decode from
             * @returns {robot.data.ServerMessage & robot.data.ServerMessage.$Shape} ServerMessage
             * @throws {Error} If the payload is not a reader or valid buffer
             * @throws {$protobuf.util.ProtocolError} If required fields are missing
             */
            ServerMessage.decodeDelimited = function(reader) {
                if (!(reader instanceof $Reader))
                    reader = new $Reader(reader);
                return this.decode(reader, reader.size());
            };

            /**
             * Verifies a ServerMessage message.
             * @function verify
             * @memberof robot.data.ServerMessage
             * @static
             * @param {Object.<string,*>} message Plain object to verify
             * @returns {string|null} `null` if valid, otherwise the reason why it is not
             */
            ServerMessage.verify = function (message, _depth) {
                if (typeof message !== "object" || message === null)
                    return "object expected";
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    return "max depth exceeded";
                let properties = {};
                if (message.telemetry != null && $Object.hasOwnProperty.call(message, "telemetry")) {
                    properties.payload = 1;
                    {
                        let error = $root.robot.data.Telemetry.verify(message.telemetry, _depth + 1);
                        if (error)
                            return "telemetry." + error;
                    }
                }
                if (message.alert != null && $Object.hasOwnProperty.call(message, "alert")) {
                    if (properties.payload === 1)
                        return "payload: multiple values";
                    properties.payload = 1;
                    {
                        let error = $root.robot.data.Alert.verify(message.alert, _depth + 1);
                        if (error)
                            return "alert." + error;
                    }
                }
                return null;
            };

            /**
             * Creates a ServerMessage message from a plain object. Also converts values to their respective internal types.
             * @function fromObject
             * @memberof robot.data.ServerMessage
             * @static
             * @param {Object.<string,*>} object Plain object
             * @returns {robot.data.ServerMessage} ServerMessage
             */
            ServerMessage.fromObject = function (object, _depth) {
                if (object instanceof $root.robot.data.ServerMessage)
                    return object;
                if (!$util.isObject(object))
                    throw $TypeError(".robot.data.ServerMessage: object expected");
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let message = new $root.robot.data.ServerMessage();
                if (object.telemetry != null) {
                    if (!$util.isObject(object.telemetry))
                        throw $TypeError(".robot.data.ServerMessage.telemetry: object expected");
                    message.telemetry = $root.robot.data.Telemetry.fromObject(object.telemetry, _depth + 1);
                }
                if (object.alert != null) {
                    if (!$util.isObject(object.alert))
                        throw $TypeError(".robot.data.ServerMessage.alert: object expected");
                    message.alert = $root.robot.data.Alert.fromObject(object.alert, _depth + 1);
                }
                return message;
            };

            /**
             * Creates a plain object from a ServerMessage message. Also converts values to other types if specified.
             * @function toObject
             * @memberof robot.data.ServerMessage
             * @static
             * @param {robot.data.ServerMessage} message ServerMessage
             * @param {$protobuf.IConversionOptions} [options] Conversion options
             * @returns {Object.<string,*>} Plain object
             */
            ServerMessage.toObject = function (message, options, _depth) {
                if (!options)
                    options = {};
                if (_depth === $undefined)
                    _depth = 0;
                if (_depth > $util.recursionLimit)
                    throw $Error("max depth exceeded");
                let object = {};
                if (message.telemetry != null && $Object.hasOwnProperty.call(message, "telemetry")) {
                    object.telemetry = $root.robot.data.Telemetry.toObject(message.telemetry, options, _depth + 1);
                    if (options.oneofs)
                        object.payload = "telemetry";
                }
                if (message.alert != null && $Object.hasOwnProperty.call(message, "alert")) {
                    object.alert = $root.robot.data.Alert.toObject(message.alert, options, _depth + 1);
                    if (options.oneofs)
                        object.payload = "alert";
                }
                return object;
            };

            /**
             * Converts this ServerMessage to JSON.
             * @function toJSON
             * @memberof robot.data.ServerMessage
             * @instance
             * @returns {Object.<string,*>} JSON object
             */
            ServerMessage.prototype.toJSON = function() {
                return ServerMessage.toObject(this, $protobuf.util.toJSONOptions);
            };

            /**
             * Gets the type url for ServerMessage
             * @function getTypeUrl
             * @memberof robot.data.ServerMessage
             * @static
             * @param {string} [prefix] Custom type url prefix, defaults to `"type.googleapis.com"`
             * @returns {string} The type url
             */
            ServerMessage.getTypeUrl = function(prefix) {
                if (prefix === $undefined)
                    prefix = "type.googleapis.com";
                return prefix + "/robot.data.ServerMessage";
            };

            return ServerMessage;
        })();

        return data;
    })();

    return robot;
})();

export {
  $root as default
};
